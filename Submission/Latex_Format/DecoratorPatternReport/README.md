# Decorator Pattern Report

Group 55, Lab 7, CS202.

## Members

- 25125074 - Nguyễn Anh Kiệt
- 25125037 - Nguyễn Trọng Tiến

## Build and test the C++17 example

```powershell
cmake -S . -B build -G Ninja
cmake --build build
ctest --test-dir build --output-on-failure
./build/decorator_demo.exe
```

## Build the LaTeX report

Run Tectonic from the `report` directory:

```powershell
tectonic main.tex
```

The Decorator report is compiled from `report/main.tex`, while its body is isolated in `report/content/decorator.tex`.

## Proxy report template for Nguyễn Trọng Tiến

The Proxy contribution is split from the Decorator report. Its starter files are:

- `report/proxy-main.tex`
- `report/content/proxy.tex`

Both reports reuse the HCMUS title page, logo, typography, colors, and page style. Compile the Proxy template from the `report` directory with:

```powershell
tectonic proxy-main.tex
```
