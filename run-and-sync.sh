
#!/bin/bash

# ==========================================
# DSA AUTOMATION - COMPILE, ORGANIZE & SYNC
# ==========================================

ROOT="$(cd "$(dirname "$0")" && pwd)"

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

TEMP_BINARY="/tmp/dsa_program_$$"
TEMP_FILE=""

cleanup() {
    rm -f "$TEMP_BINARY"
    if [ -n "$TEMP_FILE" ]; then
        rm -f "$TEMP_FILE"
    fi
}

trap cleanup EXIT

# ==========================================
# STEP 1: COMPILE
# ==========================================

echo ""
echo "========== DSA AUTOMATION =========="
echo "Compiling $(basename "$SOURCE")..."

if ! clang++ -std=c++17 "$SOURCE" -o "$TEMP_BINARY"; then
    echo "Compilation failed. Fix your code first."
    exit 1
fi

# ==========================================
# STEP 2: EXECUTE
# ==========================================

echo ""
echo "Running program..."
echo "------------------------------------"

"$TEMP_BINARY"
RUN_STATUS=$?

echo "------------------------------------"

if [ "$RUN_STATUS" -ne 0 ]; then
    echo "Program exited with an error."
    exit 1
fi

# ==========================================
# STEP 3: GET PROBLEM DETAILS
# ==========================================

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

# ==========================================
# STEP 4: CREATE TOPIC FOLDERS & ORGANIZE
# ==========================================

for DIR in \
    01_Arrays \
    02_Strings \
    03_Two_Pointers \
    04_Sliding_Window \
    05_Hashing \
    06_Binary_Search \
    07_Stack_Queue \
    08_Linked_List \
    09_Recursion_Backtracking \
    10_Trees_Graphs \
    11_Dynamic_Programming \
    12_Greedy
do
    mkdir -p "$ROOT/$DIR"

    if [ ! -f "$ROOT/$DIR/README.md" ]; then
        {
            echo "# ${DIR#*_}"
            echo ""
            echo "## Solved Problems"
            echo ""
            echo "| LeetCode | Problem | Difficulty | Solution |"
            echo "|---|---|---|---|"
        } > "$ROOT/$DIR/README.md"
    fi
done

DEST_DIR="$ROOT/$TOPIC"
FILENAME=$(basename "$SOURCE")
DEST_FILE="$DEST_DIR/$FILENAME"

if [ "$SOURCE" != "$DEST_FILE" ]; then

    if [ -e "$DEST_FILE" ]; then
        echo "Error: Destination file already exists."
        echo "No files were overwritten."
        exit 1
    fi

    mv "$SOURCE" "$DEST_FILE"

    if [ $? -ne 0 ]; then
        echo "File movement failed."
        exit 1
    fi
fi

echo ""
echo "File organized: $TOPIC/$FILENAME"

# ==========================================
# STEP 5: UPDATE TOPIC README
# ==========================================

TOPIC_README="$DEST_DIR/README.md"

TEMP_FILE=$(mktemp)

awk -F'|' -v number="$PROBLEM_NO" -v title="$TITLE" '
{
    id=$2
    name=$3

    gsub(/^[[:space:]]+|[[:space:]]+$/, "", id)
    gsub(/^[[:space:]]+|[[:space:]]+$/, "", name)

    if (number != 0 && id == number)
        next

    if (number == 0 && name == title)
        next

    print
}' "$TOPIC_README" > "$TEMP_FILE"

mv "$TEMP_FILE" "$TOPIC_README"
TEMP_FILE=""

printf '| %s | %s | %s | [%s](%s) |\n' \
    "$PROBLEM_NO" "$TITLE" "$DIFFICULTY" \
    "$FILENAME" "$FILENAME" >> "$TOPIC_README"

echo "Topic README updated."

# ==========================================
# STEP 6: UPDATE MAIN README
# ==========================================

MAIN_README="$ROOT/README.md"

if [ ! -f "$MAIN_README" ]; then
    cat > "$MAIN_README" << 'EOF'
# DSA Placement Preparation

My C++17 Data Structures and Algorithms placement preparation.

## Topics Covered

- Arrays
- Strings
- Two Pointers
- Sliding Window
- Hashing
- Binary Search
- Stack and Queue
- Linked List
- Recursion and Backtracking
- Trees and Graphs
- Dynamic Programming
- Greedy

## Problem Index

| LeetCode | Problem | Difficulty | Topic | Solution |
|---|---|---|---|---|
EOF
fi

TEMP_FILE=$(mktemp)

awk -F'|' -v number="$PROBLEM_NO" \
    -v title="$TITLE" -v topic="${TOPIC#*_}" '
{
    id=$2
    name=$3
    category=$5

    gsub(/^[[:space:]]+|[[:space:]]+$/, "", id)
    gsub(/^[[:space:]]+|[[:space:]]+$/, "", name)
    gsub(/^[[:space:]]+|[[:space:]]+$/, "", category)

    if (category == topic && number != 0 && id == number)
        next

    if (category == topic && number == 0 && name == title)
        next

    print
}' "$MAIN_README" > "$TEMP_FILE"

mv "$TEMP_FILE" "$MAIN_README"
TEMP_FILE=""

printf '| %s | %s | %s | %s | [%s](%s) |\n' \
    "$PROBLEM_NO" "$TITLE" "$DIFFICULTY" \
    "${TOPIC#*_}" "$FILENAME" \
    "$TOPIC/$FILENAME" >> "$MAIN_README"

echo "Main README updated."


# ==========================================
# STEP 7: GIT AUTOMATION
# ==========================================

cd "$ROOT" || exit 1

echo ""
echo "========== GITHUB SYNC =========="

# Check current branch
CURRENT_BRANCH=$(git branch --show-current)

if [ "$CURRENT_BRANCH" != "main" ]; then
    echo "Error: You are not on the main branch."
    echo "Current branch: $CURRENT_BRANCH"
    exit 1
fi

# Stage local changes
git add -A

# Commit only when changes exist
if git diff --cached --quiet; then
    echo "No new changes to commit."
else
    echo "Committing local changes..."

    if ! git commit -m "Solved: $TITLE"; then
        echo "Git commit failed."
        exit 1
    fi
fi

# Pull latest GitHub changes
echo ""
echo "Fetching latest changes from GitHub..."

if ! git pull --rebase origin main; then
    echo ""
    echo "Git synchronization failed."

    # Safely stop an incomplete rebase
    if [ -d "$(git rev-parse --git-path rebase-merge)" ] || \
       [ -d "$(git rev-parse --git-path rebase-apply)" ]; then
        git rebase --abort
        echo "Rebase aborted safely."
    fi

    echo "Your local commit and files are preserved."
    echo "Resolve the issue before running the script again."
    exit 1
fi

# Push updated branch
echo ""
echo "Pushing changes to GitHub..."

if git push origin main; then
    echo ""
    echo "===================================="
    echo "SUCCESSFULLY SYNCED WITH GITHUB!"
    echo "Problem: $TITLE"
    echo "Difficulty: $DIFFICULTY"
    echo "Topic: $TOPIC"
    echo "===================================="
else
    echo ""
    echo "Git push failed."
    echo "Your local commits are preserved."
    echo "Run git pull --rebase origin main and try again."
    exit 1
fi
