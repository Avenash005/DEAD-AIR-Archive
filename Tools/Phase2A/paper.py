"""Reuse the apartment kit's hand-lettered type for the weather edition."""
from pathlib import Path
s=(Path(__file__).resolve().parents[1]/'Phase1B/surfaces.py').read_text()
exec(s[:s.index("surface('Lime'")].replace('Saved/Phase1B','Saved/Phase2A'))
exec(s[s.index('glyphs='):s.index('canvas(paper)')])
exec(s[s.index("canvas('#c4b793')"):s.index("save('Daily'")].replace("POWER CUTS AGAIN","MORE RAIN AHEAD"))
save('Weather',im)
