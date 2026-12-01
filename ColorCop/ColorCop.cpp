// Copyright (c) 2024 Jay Prall
// SPDX-License-Identifier: MIT

// ColorCop.cpp : Application entry point and core initialization logic.
// Handles single‑instance enforcement, portable‑mode detection, settings
// loading/saving, and creation of the main ColorCop dialog.

#include "pch.h"
#include "ColorCop.h"
#include "ColorCopDlg.h"
#include "Defaults.h"
#include <shlobj.h>    // SHGetKnownFolderPath, FOLDERID_LocalAppData
#include <commctrl.h>  // InitCommonControlsEx, INITCOMMONCONTROLSEX

#define INI_FILE _T("\\Color_Cop.dat")
#define INI_FILE_DIR _T("\\ColorCop")

#define MONITOR_CENTER 0x0001    // center rect to monitor
#define MONITOR_CLIP 0x0000      // clip rect to monitor
#define MONITOR_WORKAREA 0x0002  // use monitor work area
#define MONITOR_AREA 0x0000      // use monitor entire area


/////////////////////////////////////////////////////////////////////////////
// Crash diagnostics

static CString GetModuleNameForAddress(LPCVOID address) {
    MEMORY_BASIC_INFORMATION mbi{};

    if (VirtualQuery(address, &mbi, sizeof(mbi)) == 0) {
        return _T("(unknown)");
    }

    TCHAR modulePath[MAX_PATH]{};

    if (GetModuleFileName(
            static_cast<HMODULE>(mbi.AllocationBase),
            modulePath,
            _countof(modulePath)) == 0) {
        return _T("(unknown)");
    }

    return CString(modulePath);
}

// cppcheck-suppress constParameterCallback
LONG WINAPI CrashHandler(EXCEPTION_POINTERS* pExceptionInfo) {
    CString msg;

    CString module =
        GetModuleNameForAddress(
            pExceptionInfo->ExceptionRecord->ExceptionAddress);

    msg.Format(
        _T("Unhandled exception detected.\n\n")
        _T("Exception code: 0x%08X\n")
        _T("Exception address: 0x%p\n")
        _T("Module: %s"),
        pExceptionInfo->ExceptionRecord->ExceptionCode,
        pExceptionInfo->ExceptionRecord->ExceptionAddress,
        module.GetString());

    ::MessageBox(
        nullptr,
        msg,
        _T("ColorCop Crash"),
        MB_OK | MB_ICONERROR);

    return EXCEPTION_EXECUTE_HANDLER;
}

/////////////////////////////////////////////////////////////////////////////
// CColorCopApp

BEGIN_MESSAGE_MAP(CColorCopApp, CWinApp)
    //{{AFX_MSG_MAP(CColorCopApp) // NOLINT(whitespace/comments)
    // NOTE - the ClassWizard will add and remove mapping macros here.
    //    DO NOT EDIT what you see in these blocks of generated code!
    //}}AFX_MSG // NOLINT(whitespace/comments)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CColorCopApp construction


CColorCopApp::CColorCopApp() {
    m_hMutex = nullptr;
}

CColorCopApp::~CColorCopApp() {
    if (m_hMutex != nullptr) {
        CloseHandle(m_hMutex);
        m_hMutex = nullptr;
    }
}

/////////////////////////////////////////////////////////////////////////////
// The one and only CColorCopApp object

CColorCopApp theApp;

/////////////////////////////////////////////////////////////////////////////
// CColorCopApp initialization

BOOL CColorCopApp::InitInstance() {
    SetUnhandledExceptionFilter(CrashHandler);

    // Initialize Windows Common Controls (required for msctls_statusbar32 and tooltips)
    INITCOMMONCONTROLSEX icex{};
    icex.dwSize = sizeof(INITCOMMONCONTROLSEX);
    icex.dwICC = ICC_WIN95_CLASSES | ICC_BAR_CLASSES | ICC_STANDARD_CLASSES;
    InitCommonControlsEx(&icex);

    // Enforce single‑instance mode unless explicitly overridden by the
    // MultipleInstances flag. If another instance is already running,
    // activate its window and terminate this one immediately.
    if (!(dlg.m_Appflags & MultipleInstances)) {
        if (InstanceRunning()) {
            BringExistingInstanceToFront();
            return FALSE;  // stop launching a second instance
        }
    }

    // Initialize and display the main dialog for this instance.
    dlg.m_PortableMode = m_PortableMode;
    m_pMainWnd = &dlg;

    int nResponse = dlg.DoModal();  // run the Color Cop dialog modally

    // Persist settings on normal exit paths (OK or Cancel).
    if (nResponse == IDOK || nResponse == IDCANCEL) {
        CloseApplication();
    }

    return FALSE;  // terminate the application after the dialog closes
}

bool CColorCopApp::BringExistingInstanceToFront() {
    // Locate the existing Color Cop dialog by its default dialog class (#32770)
    // and its exact window caption ("Color Cop"). This works because the dialog
    // uses the standard Windows dialog class and the caption is fixed in the
    // dialog resource. If either changes (e.g., localization or dynamic titles),
    // this lookup must be updated.
    HWND hWnd = FindWindow(_T("#32770"), _T("Color Cop"));
    if (!hWnd) {
        TRACE(_T("Unable to find Color Cop window to bring to front\n"));
        return false;
    }

    AllowSetForegroundWindow(ASFW_ANY);

    if (IsIconic(hWnd)) {
        ShowWindow(hWnd, SW_RESTORE);
    } else {
        ShowWindow(hWnd, SW_SHOWNORMAL);
    }

    SetForegroundWindow(hWnd);
    BringWindowToTop(hWnd);

    return true;
}

// uses a Mutex to figure out if there is an instance of color cop running
bool CColorCopApp::InstanceRunning() {
    if (!m_hMutex) {
        m_hMutex = CreateMutex(NULL, TRUE, _T("ColorCop_Mutex"));
    }
    return (m_hMutex && GetLastError() == ERROR_ALREADY_EXISTS);
}

std::filesystem::path CColorCopApp::GetSettingsFolder() {
    if (m_PortableMode) {
        // Portable mode → directory containing the EXE
        wchar_t exePath[MAX_PATH];
        GetModuleFileNameW(nullptr, exePath, MAX_PATH);
        std::filesystem::path exe(exePath);
        return exe.parent_path();
    }

    // Installed mode → LocalAppData\ColorCop
    PWSTR raw = nullptr;
    if (SUCCEEDED(SHGetKnownFolderPath(FOLDERID_LocalAppData, 0, nullptr, &raw))) {
        std::filesystem::path localAppData(raw);
        CoTaskMemFree(raw);
        return localAppData / "ColorCop";
    }

    // Fallback if LocalAppData cannot be resolved
    return std::filesystem::current_path() / "ColorCop";
}

void CColorCopApp::ClipOrCenterWindowToMonitor(HWND hwnd, UINT flags) {
    (void) flags;  // explicitly mark unused to avoid a warning

    RECT rc{};

    // GetForegroundWindow() may return nullptr and GetWindowRect() can fail.
    // Avoid persisting uninitialized coordinates into WinLocX/WinLocY.
    if (hwnd == nullptr || !GetWindowRect(hwnd, &rc)) {
        TRACE(_T("Unable to obtain window position; using default coordinates.\n"));

        dlg.WinLocX = kDefaultWinLocX;
        dlg.WinLocY = kDefaultWinLocY;
        return;
    }

    dlg.WinLocX = rc.left;
    dlg.WinLocY = rc.top;
}

BOOL CColorCopApp::InitApplication() {
    // Detect portable‑mode command‑line switches (restores pre‑5.3 behavior)
    CString cmd = GetCommandLine();
    cmd.MakeLower();

    if (cmd.Find(_T("-portable")) != -1 || cmd.Find(_T("--portable")) != -1 ||
        cmd.Find(_T("/portable")) != -1 || cmd.Find(_T("/p")) != -1) {
        m_PortableMode = true;
    }
    std::filesystem::path settingsFolder = GetSettingsFolder();
    std::filesystem::path iniPath = settingsFolder / "Color_Cop.dat";
    CString strInitFile(iniPath.wstring().c_str());

    TRACE(_T("Portable mode: %d\n"), m_PortableMode);
    TRACE(_T("INI path: %s\n"), strInitFile.GetString());

    CFile file;
    if (file.Open(strInitFile, CFile::modeRead)) {
        try {
            CArchive ar(&file, CArchive::load);
            Serialize(ar);
        } catch (CArchiveException* e) {
            e->Delete();
            TRACE(_T("Settings file corrupt or incompatible. Loading defaults.\n"));
            LoadDefaultSettings();
            ClipOrCenterWindowToMonitor(::GetForegroundWindow(), MONITOR_CENTER);
        }
    } else {
        // First time running ColorCop
        if (!m_PortableMode) {
            CreateDirectory(settingsFolder.wstring().c_str(), NULL);
        }
        LoadDefaultSettings();
        ClipOrCenterWindowToMonitor(::GetForegroundWindow(), MONITOR_CENTER);
    }


    return CWinApp::InitApplication();
}

// Load all default settings. Called when no valid .DAT file exists
void CColorCopApp::LoadDefaultSettings() {
    const COLORREF seed = kDefaultSeedColor;

    // extract RGB components from the seed color in order to set the initial color values
    dlg.m_Reddec = static_cast<int>(seed & 0xFF);
    dlg.m_Greendec = static_cast<int>((seed >> 8) & 0xFF);
    dlg.m_Bluedec = static_cast<int>((seed >> 16) & 0xFF);

    dlg.m_Appflags = AlwaysOnTop | AutoCopytoClip | ModeHTML | EasyMove |
                     Sampling1 | ExpandedDialog | MultipleInstances |
                     MAGWHILEEYEDROP | SpaceRGB;

    // Window defaults
    dlg.WinLocX = kDefaultWinLocX;
    dlg.WinLocY = kDefaultWinLocY;
    dlg.m_iSamplingOffset = kDefaultSamplingOffset;

    // Custom colors
    for (int i = 0; i < kCustomColorCount; ++i)
        dlg.CustColorBank[i] = kDefaultCustomColor;

    // History colors
    for (int i = 0; i < kHistoryCount; ++i)
        dlg.ColorHistory[i] = kDefaultColorHistory[i];
}

void CColorCopApp::CloseApplication() {
    std::filesystem::path settingsFolder = GetSettingsFolder();
    std::filesystem::path iniPath = settingsFolder / "Color_Cop.dat";
    CString strInitFile(iniPath.wstring().c_str());

    TRACE(_T("Portable mode: %d\n"), m_PortableMode);
    TRACE(_T("INI path: %s\n"), strInitFile.GetString());


    if (!m_PortableMode) {
        // Ensure folder exists in installed mode
        CreateDirectory(settingsFolder.wstring().c_str(), NULL);
    }

    CFile file;
    if (file.Open(strInitFile, CFile::modeWrite | CFile::modeCreate)) {
        CArchive ar(&file, CArchive::store);
        Serialize(ar);
    }
}

void CColorCopApp::Serialize(CArchive& ar) {
    if (ar.IsStoring()) {
        // storing code
        try {
            ar << dlg.m_Reddec;
            ar << dlg.m_Greendec;
            ar << dlg.m_Bluedec;
            ar << dlg.m_Appflags;
            ar << dlg.WinLocX;
            ar << dlg.WinLocY;
            for (int j = 0; j < kCustomColorCount; j++)  // load custom color values to array
                ar << dlg.CustColorBank[j];
            for (int w = 0; w < kHistoryCount; w++)  // save color history values
                ar << dlg.ColorHistory[w];

            ar << dlg.m_iSamplingOffset;
        } catch (CArchiveException& e) {
            TRACE(_T("Archive exception caught. Cause = %d, File = %s\n"),
                  e.m_cause,
                  e.m_strFileName.IsEmpty() ? _T("(unknown)") : e.m_strFileName.GetString());
            AfxMessageBox(IDS_ERROR_SAVING);
        }
    } else {
        // loading code
        try {
            ar >> dlg.m_Reddec;
            ar >> dlg.m_Greendec;
            ar >> dlg.m_Bluedec;
            ar >> dlg.m_Appflags;
            ar >> dlg.WinLocX;
            ar >> dlg.WinLocY;
            // load custom color values to array
            for (int j = 0; j < kCustomColorCount; j++) {
                ar >> dlg.CustColorBank[j];
            }
            // load color history values to array
            for (int w = 0; w < kHistoryCount; w++) {
                ar >> dlg.ColorHistory[w];
            }
            ar >> dlg.m_iSamplingOffset;
        } catch (CArchiveException& e) {
            TRACE(_T("Archive exception caught. Cause = %d, File = %s\n"),
                  e.m_cause,
                  e.m_strFileName.IsEmpty() ? _T("(unknown)") : e.m_strFileName.GetString());
            AfxMessageBox(IDS_ERROR_LOADING);
        }
    }
}
