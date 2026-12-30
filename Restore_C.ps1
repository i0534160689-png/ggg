# Restores Windows Explorer drive visibility only for C:.
# Preserve other drive-hiding policy bits where possible.
$ErrorActionPreference = 'Stop'
$policyPaths = @(
    'HKCU:\Software\Microsoft\Windows\CurrentVersion\Policies\Explorer',
    'HKLM:\Software\Microsoft\Windows\CurrentVersion\Policies\Explorer'
)
$mask = [int64]4 # C: is bit 2 (A:=1, B:=2, C:=4)
$failed = $false
foreach ($key in $policyPaths) {
    if (-not (Test-Path -LiteralPath $key)) { continue }
    foreach ($property in @('NoDrives', 'NoViewOnDrive')) {
        try {
            $value = (Get-ItemProperty -LiteralPath $key -Name $property -ErrorAction SilentlyContinue).$property
            if ($null -eq $value) { continue }
            $old = [uint32]$value
            $new = $old -band ([uint32]0xFFFFFFFB)
            if ($new -eq 0) {
                Remove-ItemProperty -LiteralPath $key -Name $property -ErrorAction Stop
            } elseif ($new -ne $old) {
                Set-ItemProperty -LiteralPath $key -Name $property -Value ([int]$new) -Type DWord -ErrorAction Stop
            }
            Write-Host "$key : $property updated." -ForegroundColor Green
        } catch {
            Write-Warning "Could not modify $key / $property : $_"
            $failed = $true
        }
    }
}
if ($failed) { exit 1 }
Write-Host 'Finished. Restart Explorer or sign out and back in to apply.' -ForegroundColor Green
exit 0
