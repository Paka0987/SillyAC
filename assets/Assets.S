    .section .rodata
    .balign 16
    .global silly_pack
    .hidden silly_pack
    .global silly_pack_end
    .hidden silly_pack_end
silly_pack:
    .incbin "ui.pack"
silly_pack_end:
    .byte 0
    .balign 16
    .global silly_emotes
    .hidden silly_emotes
    .global silly_emotes_end
    .hidden silly_emotes_end
silly_emotes:
    .incbin "emotes.pack"
silly_emotes_end:
    .byte 0
    .balign 16
    .global silly_voice
    .hidden silly_voice
    .global silly_voice_end
    .hidden silly_voice_end
silly_voice:
    .incbin "voice.pack"
silly_voice_end:
    .byte 0
