
#!/bin/bash

if [ -z "$1" ]; then
    echo "Usage: ./run-and-sync.sh filename.cpp"
    exit 1
fi

SOURCE="$1"

if [ ! -f "$SOURCE" ]; then
    echo "File not found: $SOURCE"
    exit 1
fi

if ! git rev-parse --is-inside-work-tree >/dev/null 2>&1; then
    echo "Not inside a Git repository."
    exit 1
fi

NAME=$(basename "$SOURCE" .cpp)
OUTPUT=$(mktemp "/tmp/${NAME}.XXXXXX")

echo "Compiling $SOURCE..."

if ! clang++ -std=c++17 "$SOURCE" -o "$OUTPUT"; then
    echo "Compilation failed. No commit created."
    rm -f "$OUTPUT"
    exit 1
fi

echo "Running program..."
"$OUTPUT"
STATUS=$?

rm -f "$OUTPUT"

if [ $STATUS -ne 0 ]; then
    echo "Execution failed. No commit created."
    exit 1
fi

echo "Adding source file..."
git add -- "$SOURCE"

if ! git diff --cached --quiet; then
    git commit -m "Solved: $NAME" || exit 1
else
    echo "No new changes to commit."
fi

echo "Pushing to GitHub..."

git push origin HEAD

if [ $? -eq 0 ]; then
    echo "Successfully synced with GitHub!"
else
    echo "Push failed. Your local commit is preserved."
    exit 1
fi
