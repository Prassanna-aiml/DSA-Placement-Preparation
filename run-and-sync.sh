
#!/bin/bash

# ==================================================
# DSA AUTOMATION
# COMPILE + EXECUTE + ORGANIZE + NOTES + GITHUB SYNC
# ==================================================

ROOT="$(cd "$(dirname "$0")" && pwd)"

# ==================================================
# STEP 0: VALIDATE SOURCE FILE
# ==================================================

if [ -z "$1" ]; then
    echo "Usage: ./run-and-sync.sh <cpp-file>"
    exit 1
fi

if [ ! -f "$1" ]; then
    echo "Error: C++ file not found."
    exit 1
fi

SOURCE="$(cd "$(dirname "$1")" && pwd)/$(basename "$1")"

case "$SOURCE" in
    "$ROOT"/*) ;;
    *)
        echo "Error: Source file must be inside DSA."
        exit 1
        ;;
esac

if [[ "$SOURCE" != *.cpp ]]; then
    echo "Error: Please provide a .cpp file."
    exit 1
fi

# ==================================================
# STEP 1: GIT SAFETY CHECKS
# ==================================================

cd "$ROOT" || exit 1

if ! git rev-parse --is-inside-work-tree >/dev/null 2>&1; then
    echo "Error: DSA folder is not a Git repository."
    exit 1
fi

CURRENT_BRANCH=$(git branch --show-current)

if [ "$CURRENT_BRANCH" != "main" ]; then
    echo "Error: Switch to main branch first."
    exit 1
fi

if ! git remote get-url origin >/dev/null 2>&1; then
    echo "Error: GitHub origin remote not configured."
    exit 1
fi

if ! git diff --quiet; then
    echo "Error: You have uncommitted changes in tracked files."
    echo "Commit or safely preserve them before continuing."
    exit 1
fi

if ! git diff --cached --quiet; then
    echo "Error: You have staged changes."
    echo "Commit or unstage them before continuing."
    exit 1
fi

# Pull latest remote changes before creating new files.

echo ""
echo "Fetching latest GitHub changes..."

if ! git pull --rebase origin main; then
    echo "Git pull failed. Resolve the issue first."
    exit 1
fi

# Check that source still exists after synchronization.

if [ ! -f "$SOURCE" ]; then
    echo "Error: Source file no longer exists."
    exit 1
fi

# ==================================================
# STEP 2: COMPILE
# ==================================================

TEMP_BINARY="/tmp/dsa_program_$$"

cleanup() {
    rm -f "$TEMP_BINARY"
}

trap cleanup EXIT

echo ""
echo "========== DSA AUTOMATION =========="
echo "Compiling $(basename "$SOURCE")..."

if ! clang++ -std=c++17 "$SOURCE" -o "$TEMP_BINARY"; then
    echo "Compilation failed. Fix your code first."
    exit 1
fi

echo "Compilation successful!"

# ==================================================
# STEP 3: EXECUTE
# ==================================================

echo ""
echo "========== PROGRAM EXECUTION =========="
echo "Enter your test input below."
echo "----------------------------------------"

"$TEMP_BINARY"
RUN_STATUS=$?

echo ""
echo "----------------------------------------"

if [ "$RUN_STATUS" -ne 0 ]; then
    echo "Program exited with an error."
    echo "No files have been organized."
    exit 1
fi

echo "Program executed successfully!"

# ==================================================
# STEP 4: GET PROBLEM DETAILS
# ==================================================

echo ""
echo "========== PROBLEM DETAILS =========="

read -r -p "LeetCode problem number (0 if not applicable): " PROBLEM_NO

if ! [[ "$PROBLEM_NO" =~ ^[0-9]+$ ]]; then
    echo "Invalid problem number."
    exit 1
fi

read -r -p "Problem title: " TITLE

if [ -z "$TITLE" ]; then
    echo "Problem title cannot be empty."
    exit 1
fi

echo ""
echo "Select difficulty:"
echo "1. Easy"
echo "2. Medium"
echo "3. Hard"

read -r -p "Enter choice: " DIFFICULTY_CHOICE

case "$DIFFICULTY_CHOICE" in
    1) DIFFICULTY="Easy" ;;
    2) DIFFICULTY="Medium" ;;
    3) DIFFICULTY="Hard" ;;
    *)
        echo "Invalid difficulty."
        exit 1
        ;;
esac

echo ""
echo "Select topic:"
echo "1. Arrays"
echo "2. Strings"
echo "3. Two Pointers"
echo "4. Sliding Window"
echo "5. Hashing"
echo "6. Binary Search"
echo "7. Stack and Queue"
echo "8. Linked List"
echo "9. Recursion and Backtracking"
echo "10. Trees and Graphs"
echo "11. Dynamic Programming"
echo "12. Greedy"

read -r -p "Enter topic number: " TOPIC_CHOICE

case "$TOPIC_CHOICE" in
    1) TOPIC="01_Arrays" ;;
    2) TOPIC="02_Strings" ;;
    3) TOPIC="03_Two_Pointers" ;;
    4) TOPIC="04_Sliding_Window" ;;
    5) TOPIC="05_Hashing" ;;
    6) TOPIC="06_Binary_Search" ;;
    7) TOPIC="07_Stack_Queue" ;;
    8) TOPIC="08_Linked_List" ;;
    9) TOPIC="09_Recursion_Backtracking" ;;
    10) TOPIC="10_Trees_Graphs" ;;
    11) TOPIC="11_Dynamic_Programming" ;;
    12) TOPIC="12_Greedy" ;;
    *)
        echo "Invalid topic."
        exit 1
        ;;
esac

TOPIC_LABEL="${TOPIC#*_}"
DEST_DIR="$ROOT/$TOPIC"

if [ ! -d "$DEST_DIR" ]; then
    echo "Error: Topic folder does not exist."
    exit 1
fi

# ==================================================
# STEP 5: GENERATE PROBLEM FOLDER NAME
# ==================================================

SLUG=$(printf '%s' "$TITLE" |
    tr '[:upper:]' '[:lower:]' |
    sed -E 's/[^a-z0-9]+/_/g; s/^_+//; s/_+$//')

if [ -z "$SLUG" ]; then
    echo "Invalid problem title."
    exit 1
fi

if [ "$PROBLEM_NO" -eq 0 ]; then
    PROBLEM_FOLDER="$SLUG"
else
    PROBLEM_FOLDER="${PROBLEM_NO}_${SLUG}"
fi

PROBLEM_DIR="$DEST_DIR/$PROBLEM_FOLDER"

CODE_FILENAME=$(basename "$SOURCE")
DEST_FILE="$PROBLEM_DIR/$CODE_FILENAME"
NOTES_FILE="$PROBLEM_DIR/NOTES.md"

TOPIC_README="$DEST_DIR/README.md"
MAIN_README="$ROOT/README.md"

# ==================================================
# STEP 6: DUPLICATE PROTECTION
# ==================================================

echo ""
echo "Checking for existing problems..."

if [ -e "$PROBLEM_DIR" ]; then
    echo "Error: Problem folder already exists."
    echo "Existing solutions will not be overwritten."
    exit 1
fi

if [ -e "$DEST_FILE" ] || [ -e "$NOTES_FILE" ]; then
    echo "Error: Destination files already exist."
    exit 1
fi

# Check existing topic README entries.

check_duplicate() {
    local FILE="$1"

    [ -f "$FILE" ] || return 0

    awk -F'|' -v n="$PROBLEM_NO" -v t="$TITLE" '
    {
        id=$2
        name=$3

        gsub(/^[[:space:]]+|[[:space:]]+$/, "", id)
        gsub(/^[[:space:]]+|[[:space:]]+$/, "", name)

        if ((n != 0 && id == n) || name == t)
            found=1
    }
    END {
        exit !found
    }
    ' "$FILE"
}

if check_duplicate "$TOPIC_README"; then
    echo "Error: Problem already exists in topic README."
    exit 1
fi

if check_duplicate "$MAIN_README"; then
    echo "Error: Problem already exists in main README."
    exit 1
fi

# ==================================================
# STEP 7: CREATE PROBLEM FOLDER AND MOVE CODE
# ==================================================

echo ""
echo "Creating problem folder..."

mkdir -p "$PROBLEM_DIR" || exit 1

if ! mv "$SOURCE" "$DEST_FILE"; then
    echo "File movement failed."
    rmdir "$PROBLEM_DIR" 2>/dev/null
    exit 1
fi

echo "Code file moved successfully."

# ==================================================
# STEP 8: CREATE NOTES.MD
# ==================================================

cat > "$NOTES_FILE" << EOF
# $TITLE

## Problem Details

- LeetCode Number: $PROBLEM_NO
- Difficulty: $DIFFICULTY
- Topic: $TOPIC_LABEL
- Language: C++17

## Problem Statement

Write the problem statement here.

## Approach

Explain your approach here.

## Algorithm

1.
2.
3.

## Time Complexity

O(...)

## Space Complexity

O(...)

## Important Concepts

-

## Edge Cases

-

## Additional Notes

Write your observations, mistakes and optimizations here.

EOF

echo "NOTES.md created successfully."

# ==================================================
# STEP 9: UPDATE TOPIC README
# ==================================================

if [ ! -f "$TOPIC_README" ]; then
    {
        echo "# $TOPIC_LABEL"
        echo ""
        echo "## Solved Problems"
        echo ""
        echo "| LeetCode | Problem | Difficulty | Solution |"
        echo "|---|---|---|---|"
    } > "$TOPIC_README"
fi

printf '| %s | %s | %s | [%s](%s/%s) |\n' \
    "$PROBLEM_NO" \
    "$TITLE" \
    "$DIFFICULTY" \
    "$CODE_FILENAME" \
    "$PROBLEM_FOLDER" \
    "$CODE_FILENAME" \
    >> "$TOPIC_README"

echo "Topic README updated."

# ==================================================
# STEP 10: UPDATE MAIN README
# ==================================================

if [ ! -f "$MAIN_README" ]; then
    echo "Error: Main README does not exist."
    exit 1
fi

printf '| %s | %s | %s | %s | [%s](%s/%s/%s) |\n' \
    "$PROBLEM_NO" \
    "$TITLE" \
    "$DIFFICULTY" \
    "$TOPIC_LABEL" \
    "$CODE_FILENAME" \
    "$TOPIC" \
    "$PROBLEM_FOLDER" \
    "$CODE_FILENAME" \
    >> "$MAIN_README"

echo "Main README updated."

# ==================================================
# STEP 11: GITHUB AUTOMATION
# ==================================================

echo ""
echo "========== GITHUB SYNC =========="

# Stage only the new problem folder and its index changes.

if ! git add -- \
    "$TOPIC/$PROBLEM_FOLDER" \
    "$TOPIC/README.md" \
    "README.md"; then

    echo "Git staging failed."
    exit 1
fi

if git diff --cached --quiet; then
    echo "No new changes to commit."
else
    echo "Committing new problem..."

    if ! git commit -m "Add: $TITLE"; then
        echo "Git commit failed."
        exit 1
    fi
fi

# ==================================================
# STEP 12: PUSH TO GITHUB
# ==================================================

echo ""
echo "Pushing changes to GitHub..."

if git push origin main; then

    echo ""
    echo "=========================================="
    echo "       SUCCESSFULLY SYNCED!"
    echo "=========================================="

    echo "Problem: $TITLE"
    echo "Difficulty: $DIFFICULTY"
    echo "Topic: $TOPIC_LABEL"
    echo "Folder: $PROBLEM_FOLDER"
    echo "Code: $CODE_FILENAME"
    echo "Notes: NOTES.md"

    echo "=========================================="

else

    echo ""
    echo "Git push failed."
    echo "Your local commit and files are preserved."
    echo "Resolve the Git issue and push again."

    exit 1
fi
