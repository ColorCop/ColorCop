# ColorCopUITests

Windows-only NUnit/FlaUI UI automation starter for ColorCop's RGB edit controls and EN_CHANGE behavior.

## Setup

1. Install the .NET 8 SDK and build ColorCop.exe (same architecture as the test runner).
2. Replace `REPLACE_RED_ID`, `REPLACE_GREEN_ID`, and `REPLACE_BLUE_ID` in `RgbEditTests.cs` with the actual numeric dialog control IDs from `ColorCop/resource.h`. Check the exposed AutomationId using Microsoft's Inspect.exe; some MFC controls may need a different locator.
3. From PowerShell, set the executable path:

   `$env:COLORCOP_EXE = 'C:\dev\ColorCop\x64\Debug\ColorCop.exe'`

   Adjust this path to your actual build output.
4. Run `dotnet test .\ColorCopUITests\ColorCopUITests.csproj` from the repository root, or add the project to your Visual Studio solution and use Test Explorer.

## Notes

- Run in an interactive, unlocked Windows desktop session, not a headless CI agent.
- The test starts a new ColorCop instance for each test. ColorCop may persist settings or enforce a single instance; consider using an isolated test configuration.
- `ReplaceText` uses Ctrl+A and keyboard typing so the edit controls receive user-like input and EN_CHANGE notifications.
- The first test asserts values after each step; it is a starter reproduction, not instrumentation that identifies the MFC handler.
- Package versions are starter pins and may be adjusted to your environment.
