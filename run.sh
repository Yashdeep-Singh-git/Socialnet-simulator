SRC="main.cpp"
OUT="main"
g++ -std=c++17 -O2 "$SRC" -o "$OUT"
if [ $? -eq 0 ]; then
    echo "Compilation successful! Running program..."
    ./"$OUT"
else
    echo "Compilation failed!"
fi