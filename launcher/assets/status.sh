if cmp -s "$WORK/libmain.so" "$LIBS/libmain.so" && [ -f "$LIBS/libmain_original.so" ]; then
    echo "loader: yes"
fi
if [ -f "$LIBS/libSillyAC.so" ]; then
    set -- $(sha256sum "$LIBS/libSillyAC.so")
    echo "menu: $1"
fi
for file in "$DATA/$GAME/files/SillyAC/EmoteSounds/"*; do
    [ -f "$file" ] && echo "sound: $(stat -c %s "$file") ${file##*/}"
done
echo "done"
