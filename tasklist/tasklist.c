#include <windows.h>
#include <tlhelp32.h>
#include <psapi.h>
#include <tchar.h>
#include <stdio.h>

#pragma comment(lib, "Psapi.lib")

int main() {
    HANDLE snap;
    PROCESSENTRY32 pe;

    snap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    if (snap == INVALID_HANDLE_VALUE) {
        _tprintf(TEXT("Khong the lay danh sach process.\n"));
        return 1;
    }

    pe.dwSize = sizeof(PROCESSENTRY32);

    if (!Process32First(snap, &pe)) {
        CloseHandle(snap);
        _tprintf(TEXT("Khong doc duoc tien trinh dau tien.\n"));
        return 1;
    }

    // Tiêu đề
    _tprintf(TEXT("%-40s %-6s %-12s %-8s %-10s\n"),
        TEXT("Image Name"), TEXT("PID"),
        TEXT("Session Name"), TEXT("Sess#"),
        TEXT("Mem Usage"));
    _tprintf(TEXT("--------------------------------------------------------------------------\n"));

    do {
        DWORD pid = pe.th32ProcessID;

        // Lấy Session ID + Session Name
        DWORD sessionId = 0;
        TCHAR sessionName[16] = TEXT("Services");
        if (ProcessIdToSessionId(pid, &sessionId)) {
            _tcscpy_s(sessionName, 16, (sessionId == 0) ? TEXT("Services") : TEXT("Console"));
        }

        //Lấy Mem Usage
        SIZE_T memKB = 0;
        HANDLE hProcess = OpenProcess(PROCESS_QUERY_INFORMATION | PROCESS_VM_READ, FALSE, pid);
        if (hProcess) {
            PROCESS_MEMORY_COUNTERS pmc;
            if (GetProcessMemoryInfo(hProcess, &pmc, sizeof(pmc)))
                memKB = pmc.WorkingSetSize / 1024;
            CloseHandle(hProcess);
        }

        //In ra
        _tprintf(TEXT("%-40s %-6lu %-12s %-8lu %zu K\n"),
            pe.szExeFile,
            pid,
            sessionName,
            sessionId,
            memKB);

    } while (Process32Next(snap, &pe));

    CloseHandle(snap);
    return 0;
}
