# Restore C Drive (Windows 10 / 11)

A tiny, offline utility to restore **C:** drive visibility in Windows Explorer when it has been hidden using the `NoDrives` or `NoViewOnDrive` registry policy.

## Running

1. Click **Code → Download ZIP** at the top of this repository, and extract the ZIP.
2. Double-click **Restore_C.cmd**.
3. Approve the Windows **User Account Control** prompt if shown.
4. Sign out and back in, or restart Windows Explorer, to refresh the display.

There is **no need to install Python or PowerShell separately**. Windows already provides PowerShell.

**Important:** This only clears the C-drive bit from the specified drive-hiding policies in both current-user and machine-wide policy locations. Other drive restrictions are preserved. If the restriction is enforced through Group Policy, kiosk software, or another security product, it may return. The utility does not bypass administrator authentication or remove other security controls.

The `.cmd` file requires `Restore_C.ps1` in the **same directory**.

## Run the script manually as an administrator

Right-click the Windows Start button, select **Terminal (Admin)** / **Windows PowerShell (Admin)**, then run the script from its extracted location using:

```powershell
powershell.exe -NoProfile -ExecutionPolicy Bypass -File "C:\path\to\Restore_C.ps1"
```

## No executable release yet

The included `.cmd` is a double-clickable Windows launcher, not a compiled `.exe`. It raises the normal UAC consent prompt when needed.
