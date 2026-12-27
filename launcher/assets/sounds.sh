sound_folder
say "Putting them in the EmoteSounds folder"
for file in "$WORK/sounds/"*; do
    [ -f "$file" ] || fail "There are no sounds to copy"
    case "$file" in *.part) continue ;; esac
    put "$file" "$FOLDER/${file##*/}" "$OWNER" "$LABEL" 660
done
echo "done"
