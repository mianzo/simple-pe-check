<div align="center">

<img src="assets/banner.png" alt="pe-check" width="554">

<br>

![C++](https://img.shields.io/badge/language-C%2B%2B-8b7cf6?style=flat-square&labelColor=0b0910)
![Windows](https://img.shields.io/badge/platform-Windows-8b7cf6?style=flat-square&labelColor=0b0910)
![MSVC](https://img.shields.io/badge/build-MSVC-8b7cf6?style=flat-square&labelColor=0b0910)

</div>

<br>

## 🔍 What it is

`pe-check` reads the raw bytes of a file and checks whether it's a real **PE** (Portable Executable: `.exe`, `.dll`, ...), then tells you which architecture it was built for.

A text file renamed to `.exe`? Caught. A file that starts with `MZ` but has nothing behind it? Caught too.

> [!NOTE]
> Learning project: my first step into low-level C++, the PE format and malware analysis.

<br>

## ⚙️ How it works

```
 offset 0x00   ┌──────────────────────┐
               │ "MZ"                 │  1. DOS signature
               │ ...                  │
 offset 0x3C   │ e_lfanew ────────────┼──┐  2. where the PE header lives
               └──────────────────────┘  │
                                         ▼
 offset e_lfanew ┌────────────────────────┐
                 │ "PE\0\0"               │  3. PE signature
                 │ Machine (2 bytes) ─────┼──── 4. architecture
                 └────────────────────────┘
```

| Machine  | Architecture |
| :------- | :----------- |
| `0x014c` | x86 · 32-bit |
| `0x8664` | x64 · 64-bit |

Missing files and truncated headers are handled: the tool stops cleanly instead of reading garbage.

<br>

## 🛠️ Build

From a **Developer PowerShell for VS**:

```powershell
cl /EHsc /W4 /utf-8 main.cpp
```

<br>

## 🚀 Usage

```powershell
.\main.exe <file>
```

```text
PS> .\main.exe C:\path\to\Firefox.exe

  ___________________________
   Mianzo PE  ·  PE analyzer
  ‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾

[!] : PE (.exe / .dll) detected.
[INFO] x64 bits.
```

<br>

## 📚 Reference

- [PE Format, Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/debug/pe-format)
