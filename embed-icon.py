from pathlib import Path
root = Path(__file__).resolve().parents[1]
icon = (root / 'src' / 'arteflex.ico').read_bytes()
output = 'static const unsigned char ICON_DATA[] = {\n' + ',\n'.join(','.join(map(str, icon[i:i+24])) for i in range(0, len(icon), 24)) + '\n};\n'
(root / 'src' / 'icon.h').write_text(output, encoding='ascii')
