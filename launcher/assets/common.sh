say() { echo "step: $1"; }

fail() {
    echo "error: $1"
    exit 1
}

label() {
    set -- $(ls -Zd "$1")
    echo "$1"
}

owner() { stat -c %u:%g "$1"; }

sound_folder() {
    [ -d "$DATA" ] || fail "Could not find the storage of your headset"
    OWNER="$APP:$(stat -c %g "$DATA")"
    LABEL=$(label "$DATA")
    FOLDER="$DATA"
    if [ -d "$DATA/$GAME/files/HamburburAC" ] && [ ! -e "$DATA/$GAME/files/SillyAC" ]; then
        mv "$DATA/$GAME/files/HamburburAC" "$DATA/$GAME/files/SillyAC" || fail "Could not move your old menu folder"
    fi
    for part in "$GAME" files SillyAC EmoteSounds; do
        FOLDER="$FOLDER/$part"
        [ -d "$FOLDER" ] && continue
        mkdir "$FOLDER" && chown "$OWNER" "$FOLDER" && chmod 2770 "$FOLDER" && chcon "$LABEL" "$FOLDER" || fail "Could not make $FOLDER"
    done
    LABEL=$(label "$FOLDER")
}

put() {
    rm -f "$2.new"
    cp "$1" "$2.new" && chown "$3" "$2.new" && chmod "${5:-755}" "$2.new" && chcon "$4" "$2.new" && cmp -s "$1" "$2.new" && mv -f "$2.new" "$2" && return
    rm -f "$2.new"
    fail "Could not write $2"
}
