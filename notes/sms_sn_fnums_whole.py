# Joe Kennedy 2024
# Create asm include of SN76489 fnums

import math

note_names = ["C", "C#", "D", "D#", "E", "F", "F#", "G", "G#", "A", "A#", "B"]

MUSIC_CLOCK = 3579545.0

# start at C0
# the fnums will initially have more bits than the SN's registers can handle
# but we'll be shifting them down
START_NOTE = 36

# midi note frequencies for all notes
midi_note_frequencies = []

for n in range(0, 128):
    midi_note_frequencies.append(math.pow(2.0, (START_NOTE + n - 69)/12.0) * 440.0)

# fnum values for the sn chip for the given frequencies
fnums = []

for n in range(0, 128):
    freq = round(MUSIC_CLOCK / ( 2 * 16 * midi_note_frequencies[n]))
    freq = freq << 4
    fnums.append(freq)

outfile = open("music_driver/sn/fnums_sn_whole.inc", "w")

outfile.write("sn_tone_lookup_whole:\n")

for n in range(0, 128):
    outfile.write("; " + note_names[n % 12] + str(math.floor(n/12)) + "\n")
    outfile.write(".dw " + hex(fnums[n]) + "\n")

outfile.close()