# Exports a YOLO model to ONNX into ./models. Requires Python on PATH.
#   .\scripts\export_model.ps1                 # yolo11n, 640x640
#   .\scripts\export_model.ps1 -Model yolov8n.pt
param(
    [string]$Model = "yolo11n.pt",
    [int]$ImageSize = 640
)

$ErrorActionPreference = "Stop"
$models = Join-Path (Split-Path -Parent $PSScriptRoot) "models"

python -m pip install --upgrade ultralytics

Push-Location $models
try {
    yolo export model=$Model format=onnx imgsz=$ImageSize
}
finally {
    Pop-Location
}
