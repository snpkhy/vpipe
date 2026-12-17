# Models

ONNX models are not committed (see `.gitignore`). Create one with:

```powershell
.\scripts\export_model.ps1
```

This writes `yolo11n.onnx` (640x640 input, output `[1, 84, 8400]`) into this folder.
