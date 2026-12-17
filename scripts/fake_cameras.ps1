# Streams a local video file as N looping RTSP "cameras": rtsp://localhost:8554/cam1 .. camN
# Requires mediamtx running locally (https://github.com/bluenviron/mediamtx) and ffmpeg on PATH.
#   .\scripts\fake_cameras.ps1 -Video .\video.mp4 -Count 4
param(
    [Parameter(Mandatory = $true)][string]$Video,
    [int]$Count = 4
)

$ErrorActionPreference = "Stop"
$videoPath = (Resolve-Path $Video).Path

for ($i = 1; $i -le $Count; $i++) {
    $url = "rtsp://localhost:8554/cam$i"
    Start-Process ffmpeg -WindowStyle Minimized -ArgumentList @(
        "-hide_banner", "-loglevel", "warning",
        "-re", "-stream_loop", "-1", "-i", "`"$videoPath`"",
        "-c", "copy", "-f", "rtsp", $url)
    Write-Host "cam$i -> $url"
}

Write-Host "Stop them with: Get-Process ffmpeg | Stop-Process"
