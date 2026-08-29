# CS202 Group 55 — Design Patterns Seminar

This repository contains the seminar materials produced by Group 55 for **CS202 — Software Design Patterns**. The project studies three design patterns and their implementation in modern C++:

- Strategy
- Proxy
- Decorator

The submission includes LaTeX reports for Proxy and Decorator, C++ implementations, Strategy presentation source listings, seminar presentations, contribution and change records, and group-level AI usage documentation.

## Project Links

- **GitHub repository:** [CS202-Seminar](https://github.com/kietanhnguyen2007/CS202-Seminar)
- **Canva presentation:** [CS202 Strategy Pattern](https://www.canva.com/design/DAHNYeM4zpo/2zXIYVtBYbC-Qw2p-q-Epw/edit)

## Repository Structure

```text
CS202-Seminar/
├── Submission/
│   ├── 01_AI_Usage_Declaration_and_AI_Chat_Log/
│   │   ├── AI Chat Log.md
│   │   └── AI Usage Declaration.md
│   ├── 02_Changes/
│   │   └── Changes.md
│   ├── 03_Presentation(Strategy)/
│   │   ├── CS202 - Strategy Pattern.pptx
│   │   ├── CS202 - Strategy Pattern.pdf
│   │   └── strategy_pattern_AI_generated.pdf
│   ├── 04_Presentation(Proxy and Decorator)/
│   │   ├── Group55_Proxy_Pattern_Report.pdf
│   │   └── Group55_Decorator_Pattern_Report.pdf
│   ├── 05_Document/
│   │   ├── ProxyPatternReport/
│   │   │   ├── report/
│   │   │   ├── source/
│   │   │   └── CMakeLists.txt
│   │   └── DecoratorPatternReport/
│   │       ├── report/
│   │       ├── source/
│   │       └── CMakeLists.txt
│   ├── 06_Source_Code/
│   │   ├── Proxy/
│   │   ├── Decorator/
│   │   └── Strategy/
│   │       └── slide_listings/
│   └── 07_Member_Contribution/
│       └── 2025-2026-HK3-Group55-Project Evaluation.xlsx
└── README.md
```

## Reports and Source Code

| Pattern | Primary document | C++ source |
| --- | --- | --- |
| Strategy | [Presentation PDF](Submission/03_Presentation%28Strategy%29/CS202%20-%20Strategy%20Pattern.pdf) | [Slide source listings](Submission/06_Source_Code/Strategy/slide_listings) |
| Proxy | [LaTeX report](Submission/05_Document/ProxyPatternReport/report) | [Source](Submission/06_Source_Code/Proxy) |
| Decorator | [LaTeX report](Submission/05_Document/DecoratorPatternReport/report) | [Source](Submission/06_Source_Code/Decorator) |

The Proxy and Decorator reports are independent LaTeX projects. Each contains its own `main.tex`, content files, bibliography, HCMUS report style, image assets, implementation, and tests. The Strategy source directory contains the C++ examples transcribed from slides 12–14 and 17–19 of the presentation.

## Seminar Presentations

The Strategy presentation is available in three formats:

- [PowerPoint deck](Submission/03_Presentation%28Strategy%29/CS202%20-%20Strategy%20Pattern.pptx)
- [PowerPoint PDF export](Submission/03_Presentation%28Strategy%29/CS202%20-%20Strategy%20Pattern.pdf)
- [AI-generated presentation PDF](Submission/03_Presentation%28Strategy%29/strategy_pattern_AI_generated.pdf)

The submitted Proxy and Decorator report PDFs are also available:

- [Proxy Pattern report](Submission/04_Presentation%28Proxy%20and%20Decorator%29/Group55_Proxy_Pattern_Report.pdf)
- [Decorator Pattern report](Submission/04_Presentation%28Proxy%20and%20Decorator%29/Group55_Decorator_Pattern_Report.pdf)

## AI Usage Documentation

The finalized group-level AI disclosure documents are available here:

- [AI Usage Declaration](Submission/01_AI_Usage_Declaration_and_AI_Chat_Log/AI%20Usage%20Declaration.md)
- [AI Chat Log](Submission/01_AI_Usage_Declaration_and_AI_Chat_Log/AI%20Chat%20Log.md)

These documents describe the AI-assisted tasks, recorded interactions, review process, and responsibility retained by the group members.

## Contribution and Change Records

- [Member contribution spreadsheet](Submission/07_Member_Contribution/2025-2026-HK3-Group55-Project%20Evaluation.xlsx)
- [Project change log](Submission/02_Changes/Changes.md)

## Compiling a Report

The report template uses `fontspec`, so compile with XeLaTeX or Tectonic rather than pdfLaTeX.

Using `latexmk`:

```sh
cd Submission/05_Document/DecoratorPatternReport/report
latexmk -xelatex main.tex
```

Replace `DecoratorPatternReport` with `ProxyPatternReport` to build the Proxy report. Both reports have been verified to compile successfully with XeLaTeX and BibTeX.

Using Tectonic from either report directory:

```sh
tectonic main.tex
```

## Building and Testing the C++ Examples

From either `ProxyPatternReport` or `DecoratorPatternReport`:

```sh
cmake -S . -B build -G Ninja
cmake --build build
ctest --test-dir build --output-on-failure
```

The standalone copies under `Submission/06_Source_Code` mirror the report implementations. Strategy listings are focused slide examples rather than one combined executable.

## Group Members

| Full name | Student ID |
| --- | ---: |
| Nguyễn Anh Kiệt | 25125074 |
| Nguyễn Trọng Tiến | 25125037 |

## Academic Information

- **Course:** CS202 — Software Design Patterns
- **Class group:** Group 55
- **Program:** Advanced Program in Computer Science (APCS)
- **University:** University of Science, Vietnam National University Ho Chi Minh City
- **Faculty:** Faculty of Information Technology
