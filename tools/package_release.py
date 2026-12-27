"""Pacote local de fontes reproduzível, sem motor gráfico ou dependências."""
import argparse
import hashlib
from io import BytesIO
from pathlib import Path
import zipfile

ROOT = Path(__file__).resolve().parents[1]
FILES = (
    '.github/workflows/ci.yml',
    '.github/workflows/python-physics.yml',
    '.github/workflows/sfml-laboratory.yml',
    '.gitignore',
    'CHANGELOG.md',
    'CMakeLists.txt',
    'LICENSE',
    'README.md',
    'core.py',
    'docs/ENGENHARIA_REVERSA.md',
    'docs/specs/001-contato-exato-do-chao.md',
    'docs/specs/002-normalizacao-vetorial.md',
    'docs/specs/relogio-pausa-reset.md',
    'src/main.cpp',
    'src/physics.hpp',
    'src/physics/analysis.py',
    'src/physics/collision.py',
    'src/physics/forces.py',
    'src/physics/motion.py',
    'src/physics/vector2.py',
    'src/physics/world.py',
    'src/simulation_clock.hpp',
    'src/window_title.hpp',
    'tests/physics_test.cpp',
    'tests/test_analysis.py',
    'tests/test_collision.py',
    'tests/test_contact_resolution.py',
    'tests/test_core.py',
    'tests/test_forces.py',
    'tests/test_motion.py',
    'tests/test_motion_diagnostics.py',
    'tests/test_package.py',
    'tests/test_vector2.py',
    'tests/test_vector_geometry.py',
    'tests/test_world.py',
    'tests/window_title_test.cpp',
    'tools/package_release.py',
)

def build(destination):
    contents = {}
    for name in FILES:
        source = ROOT / name
        if source.is_symlink() or not source.is_file():
            raise ValueError(f"Fonte ausente ou vinculada: {name}")
        contents[name] = source.read_bytes()
    contents["SHA256SUMS"] = "".join(
        f"{hashlib.sha256(data).hexdigest()}  {name}\n"
        for name, data in sorted(contents.items())
    ).encode("ascii")
    buffer = BytesIO()
    with zipfile.ZipFile(buffer, "w", compression=zipfile.ZIP_STORED) as archive:
        for name, data in sorted(contents.items()):
            entry = zipfile.ZipInfo(name, (1980, 1, 1, 0, 0, 0))
            entry.create_system = 3
            entry.external_attr = 0o100644 << 16
            archive.writestr(entry, data)
    with Path(destination).open("xb") as target:
        target.write(buffer.getbuffer())

if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("output", type=Path)
    args = parser.parse_args()
    build(args.output)
