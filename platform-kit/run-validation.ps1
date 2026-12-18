param(
    [Parameter(Position=0)]
    [string]$Binary = ".\ellinika-c.exe",
    [string]$Output = "PLATFORM-VALIDATION.json",
    [string]$Text = "PLATFORM-VALIDATION.txt"
)
$ErrorActionPreference = "Stop"
& $Binary platform validate --output $Output --text $Text
exit $LASTEXITCODE
