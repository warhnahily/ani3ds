#!/usr/bin/env python3
"""Generate a short silent PCM track for bannertool's 3DS banner."""
import argparse
import wave

parser = argparse.ArgumentParser()
parser.add_argument("output")
parser.add_argument("--seconds", type=float, default=0.5)
args = parser.parse_args()

rate = 32728
frames = max(1, int(rate * args.seconds))
with wave.open(args.output, "wb") as wav:
    wav.setnchannels(1)
    wav.setsampwidth(2)
    wav.setframerate(rate)
    wav.writeframes(b"\x00\x00" * frames)
