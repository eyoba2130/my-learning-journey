# Unit 6: Image Data Compression (Introduction)

> Slides 155-156 | 6 hours in the outline

The slides provided contain only the introduction to this unit.

## What is Image Compression?

- A way to reduce the size of images to manage **storage space** and speed up **data transmission**.
- It converts an image file to a smaller size so it takes less space than the original.
- The goal is to reduce size in bytes while retaining quality, so the image fits in a given amount of disk or memory.
- An **encoder** performs the compression. Less critical data (inessential details of colors or pixels) is removed to cut file size without ruining the visual appearance.

## Types of Image Compression

| Type | Idea | Example formats (from Unit 2) |
|------|------|------------------------------|
| **Lossy** | Some detail is discarded permanently | JPEG |
| **Lossless** | The original can be rebuilt exactly | GIF, PNG |

> The slides only list "Lossy vs Lossless" as headings. See your lecture notes for the algorithms covered in class.

## Review Questions

1. Why do we compress images?
2. What does an encoder do?
3. Differentiate lossy and lossless compression with a format example for each.