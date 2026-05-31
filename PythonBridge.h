name: NakeEngine — Build & Release

on:
  push:
    tags:
      - 'v*.*.*'
  pull_request:
    branches: [main, beta, dev]

jobs:
  # ============================================================
  build:
  # ============================================================
    name: Build (${{ matrix.os }})
    runs-on: ${{ matrix.os }}
    strategy:
      matrix:
        os: [ubuntu-22.04, windows-2022, macos-14]

    steps:
      - uses: actions/checkout@v4

      - name: Setup Python 3.11
        uses: actions/setup-python@v5
        with:
          python-version: '3.11'

      - name: Install deps (Ubuntu)
        if: runner.os == 'Linux'
        run: |
          sudo apt-get update -qq
          sudo apt-get install -y libsdl2-dev libgl-dev libglu1-mesa-dev

      - name: Install deps (macOS)
        if: runner.os == 'macOS'
        run: brew install sdl2

      - name: Configure CMake
        run: cmake -B build -DCMAKE_BUILD_TYPE=Release

      - name: Build
        run: cmake --build build --config Release --parallel

      - name: Upload artifact
        uses: actions/upload-artifact@v4
        with:
          name: NakeEngine-${{ matrix.os }}
          path: |
            build/NakeEngine*
            game_example/
            tools/
            version.json
            README.md

  # ============================================================
  release:
  # ============================================================
    name: Create GitHub Release
    needs: build
    runs-on: ubuntu-latest
    if: startsWith(github.ref, 'refs/tags/')

    steps:
      - uses: actions/checkout@v4

      - name: Download all artifacts
        uses: actions/download-artifact@v4
        with:
          path: dist/

      - name: Package Linux
        run: |
          cd dist/NakeEngine-ubuntu-22.04
          zip -r ../../NakeEngine-linux-x64.zip .
          sha256sum ../../NakeEngine-linux-x64.zip | awk '{print $1}' > ../../NakeEngine-linux-x64.zip.sha256

      - name: Package Windows
        run: |
          cd dist/NakeEngine-windows-2022
          zip -r ../../NakeEngine-windows-x64.zip .
          sha256sum ../../NakeEngine-windows-x64.zip | awk '{print $1}' > ../../NakeEngine-windows-x64.zip.sha256

      - name: Package macOS
        run: |
          cd dist/NakeEngine-macos-14
          zip -r ../../NakeEngine-macos-arm64.zip .
          sha256sum ../../NakeEngine-macos-arm64.zip | awk '{print $1}' > ../../NakeEngine-macos-arm64.zip.sha256

      - name: Create Release
        uses: softprops/action-gh-release@v2
        with:
          name: "NakeEngine ${{ github.ref_name }}"
          draft: false
          prerelease: ${{ contains(github.ref_name, 'beta') || contains(github.ref_name, 'alpha') }}
          generate_release_notes: true
          files: |
            NakeEngine-linux-x64.zip
            NakeEngine-linux-x64.zip.sha256
            NakeEngine-windows-x64.zip
            NakeEngine-windows-x64.zip.sha256
            NakeEngine-macos-arm64.zip
            NakeEngine-macos-arm64.zip.sha256
        env:
          GITHUB_TOKEN: ${{ secrets.GITHUB_TOKEN }}
