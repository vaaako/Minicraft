#!/usr/bin/env python3

# https://www.mrspeaker.net/2011/12/30/colorising-sprites-1/
# https://github.com/konchunas/minicraft-psp/blob/master/Color.h

# Lookup table for 216 colors
lut = [(0, 0, 0)] * 256
for r in range(6):
	for g in range(6):
		for b in range(6):
			lut[r * 36 + g * 6 + b] = (r * 51, g * 51, b * 51)

def color_get(d):
	if d < 0: return None # Transparent
	r = (d // 100) % 10
	g = (d //  10) % 10
	b = d % 10

	if r > 5 or g > 5 or b > 5:
		raise ValueError(f"Invalid Minicraft color {d}: digits must be 0-5")

	return lut[r * 36 + g * 6 + b] # lookup

def desaturate(rgb, amount=0.4):
	if rgb is None: return None
	r, g, b = rgb
	# calculate luminance
	gray = int(r * 0.299 + g * 0.587 + b * 0.114)
	# mix original with gray
	nr = int(r * (1 - amount) + gray * amount)
	ng = int(g * (1 - amount) + gray * amount)
	nb = int(b * (1 - amount) + gray * amount)
	return (nr, ng, nb)

def format_rgba(rgb, alpha=255):
	if rgb is None:
		return "RGBA(0, 0, 0, 0), // transparent"
	r, g, b = rgb
	return f"RGBA({r:3}, {g:3}, {b:3}, {alpha})"

values = input("Type the 4 values splited by a comma (ex: -1, 100, 220, 532): ")
a, b, c, d = [int(v.strip()) for v in values.split(",")]

print("\nPalette pal = Palette {")
for i, val in enumerate([a, b, c, d]):
	rgb = color_get(val)
	rgb = desaturate(rgb)
	rgba = format_rgba(rgb)
	print(f"\t{rgba}, // idx {i}: {val}")
print("};")

