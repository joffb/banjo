# Joe Kennedy 2024
# Create asm include of SN76489 fnums

import math

note_names = ["C", "C#", "D", "D#", "E", "F", "F#", "G", "G#", "A", "A#", "B"]

MUSIC_CLOCK = 3579545.0
STEP_COUNT = 16

# start at C0
# the fnums will initially have more bits than the SN's registers can handle
# but we'll be shifting them down
START_NOTE = 36

# midi note frequencies for lowest octave of 12 notes
# with a number of steps in between
midi_note_frequencies = {}

for n in range(START_NOTE, 128):
    midi_note_frequencies[n] = (math.pow(2.0, (n - 69)/12.0) * 440.0)

# fnum values for the sn chip for the given frequencies
fnums = {}

for n in range(START_NOTE, 128):
    fnum = round(MUSIC_CLOCK / ( 2 * 16 * midi_note_frequencies[n]))
    fnums[n] = (fnum)

total_error_fnum = {}

for n in range(START_NOTE, 128):

    octave = math.floor(n / 12)
    note = n % 12

    if octave not in total_error_fnum:
        total_error_fnum[octave] = 0;

    octave_shift = octave - 3 - 4

    if octave_shift < 0:
        fnum = fnums[START_NOTE + note] << abs(octave_shift)

    elif octave_shift > 0:
        fnum = fnums[START_NOTE + note] >> octave_shift

    else:
        fnum = fnums[START_NOTE + note]

    # rounding
    fnum = fnum + 8

    fnum = fnum >> 4

    #print(note_names[note] + str(octave) + " : ")
    #print(str(MUSIC_CLOCK / (32 * fnum))  + "hz")
    #print(str(MUSIC_CLOCK / (32 * fnums[n])) + "hz")
    #print(str((MUSIC_CLOCK / (32 * fnum)) - ((MUSIC_CLOCK / (32 * fnums[n])))) + "hz" )
    #print(hex(fnum) + " - " + hex(fnums[n]) + " == " + str(fnum - fnums[n]))

    total_error_fnum[octave] += abs(fnum - fnums[n])

print("total_error_fnum:")

for octave in total_error_fnum:
    print(str(octave) + ":" + str(total_error_fnum[octave]))
    
#print(fnums)