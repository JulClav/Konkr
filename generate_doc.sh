./install.sh

rm -rf docs/doxygen

cd build
cmake --build . --target doc_doxygen
cd ..
mv build/docs/html docs/doxygen

echo ""
echo "The documentation has been generated in "docs/doxygen/". Use the index.html to see it on your browser."

HTML_FILE="docs/doxygen/index.html"

# Open with default browser in background
if command -v xdg-open > /dev/null; then
    nohup xdg-open "$HTML_FILE" > /dev/null 2>&1 &
elif command -v open > /dev/null; then
    nohup open "$HTML_FILE" > /dev/null 2>&1 &
elif command -v start > /dev/null; then
    start "" "$HTML_FILE"
else
    echo "No supported open command found"
    exit 1
fi
