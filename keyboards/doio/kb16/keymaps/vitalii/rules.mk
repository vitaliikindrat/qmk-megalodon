ENCODER_MAP_ENABLE = yes
# Presses register on the first edge (no debounce wait), per key: osu! latency
DEBOUNCE_TYPE = asym_eager_defer_pk
# LED data from a hardware timer + DMA instead of bit-banging: the bit-banged signal
# glitched about ten times a second on this board (whole pad pulsing).
WS2812_DRIVER = pwm
