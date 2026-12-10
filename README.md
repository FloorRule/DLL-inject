# DLL-inject

A Windows C/C++ DLL injector that monitors for `notepad.exe` and injects a custom DLL (`DLLLIB.dll`) using `CreateRemoteThread` and `LoadLibraryA`, displaying message boxes on process attach and detach.

## Repository Structure

- `DLL-inject/` – The injector application that waits for `notepad.exe`, resolves `LoadLibraryA`, allocates memory in the target process, writes the DLL path, and triggers injection via a remote thread.
- `DLL/` – The payload DLL (`mydll.h` + implementation) exporting `enterMsg()` and `exitMsg()`, which display `MessageBoxA` popups on `DLL_PROCESS_ATTACH` and `DLL_PROCESS_DETACH`.
- `LICENSE` – Project license.

## How It Works

### 1. Injector (`DLL-inject/`)
1. Resolves the full path to `DLLLIB.dll` in the current working directory via `GetFullPathNameA`.
2. Polls for a running `notepad.exe` process (`GetProcessId2`). If it isn't open yet, it waits until `notepad.exe` starts.
3. Retrieves the address of `LoadLibraryA` from `Kernel32.dll`.
4. Opens the target process with `OpenProcess(PROCESS_ALL_ACCESS, ...)`.
5. Allocates memory in `notepad.exe` with `VirtualAllocEx` and writes the DLL path using `WriteProcessMemory`.
6. Calls `CreateRemoteThread` starting at `LoadLibraryA` with the allocated DLL path string as its argument.
7. Waits for the remote thread to finish (`WaitForSingleObject`), closes handles, and monitors until `notepad.exe` closes.

### 2. Payload DLL (`DLL/`)
- **`enterMsg()`**: Displays `"HELLO THERE!, How are you doing?"` when `DllMain` receives `DLL_PROCESS_ATTACH`.
- **`exitMsg()`**: Displays `"BYE BYE!, See you soon:)"` when `DllMain` receives `DLL_PROCESS_DETACH`.

## Building

1. Open the solution/projects in Visual Studio.
2. Build the **`DLL`** project:
   - Make sure `DLL_EXPORT` is defined in the DLL source/preprocessor settings.
   - Ensure the compiled output is named **`DLLLIB.dll`** (to match `GetFullPathNameA("DLLLIB.dll", ...)` in the injector).
3. Build the **`DLL-inject`** project.
4. **Important:** Build both projects for the **same architecture as `notepad.exe`** (typically **x64** on 64-bit Windows).

## Usage

1. Place `DLLLIB.dll` in the same working directory as the compiled injector `.exe`.
2. Run the injector (run as Administrator if needed).
3. Open **Notepad** (`notepad.exe`) — or have it already running.
4. Once `notepad.exe` is detected, `DLLLIB.dll` is injected and the `"HELLO THERE!, How are you doing?"` message box will appear.

## Notes

- **Architecture mismatch:** Injecting a 32-bit (`x86`) DLL into 64-bit (`x64`) `notepad.exe` (or vice versa) will fail. Keep the injector, DLL, and target process on the same architecture.
- **Working directory:** Because the injector looks up `"DLLLIB.dll"` relative to the current working directory, running the `.exe` from a different folder without `DLLLIB.dll` next to it will prevent `LoadLibraryA` from finding the DLL.
- **Windows 11 Notepad / Loader Lock:** Note that calling `MessageBoxA` inside `DllMain` is useful for simple demonstrations, though Windows loader-lock behavior (or packaged Notepad apps on newer Windows versions) can affect `DLL_PROCESS_DETACH` popups on exit.

## Disclaimer

This project is intended for educational and authorized testing purposes only.
