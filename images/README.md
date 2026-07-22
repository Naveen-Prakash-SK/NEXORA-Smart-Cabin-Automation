# 📁 images/

This folder contains all images referenced in the README.md and other documentation.

## Expected Files

| File | Description | Used In |
|---|---|---|
| `banner.png` | Project banner (1280×640 recommended) | README.md header |
| `architecture.png` | System architecture / block diagram | README.md |
| `prototype.jpg` | Photo of physical prototype | README.md |
| *(additional result images)* | Graphs, screenshots, results | README.md results section |

## How to Add Images

1. Place your images in this folder using the exact filenames above
2. They are automatically referenced in `README.md`:

```markdown
![Project Banner](images/banner.png)
![System Architecture](images/architecture.png)
![Prototype](images/prototype.jpg)
```

## Image Guidelines

- **Banner**: 1280×640px PNG, shows project name and key visuals
- **Architecture**: Block diagram showing ESP32 ↔ sensors ↔ cloud data flow
- **Prototype**: Clear photo of assembled hardware on white/neutral background
- **Format**: PNG for diagrams, JPG for photos
- **Size**: Keep under 2MB per image for fast loading on GitHub
