sound_folder
OLD="$DATA/$GAME/files/SillyAC/Sounds"
while read -r name; do
    [ -f "$OLD/$name" ] && [ ! -e "$FOLDER/$name" ] || continue
    mv "$OLD/$name" "$FOLDER/$name" || fail "Could not move $name"
done < "$WORK/sounds.txt"
echo "done"
