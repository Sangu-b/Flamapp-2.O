# Flamapp

A real-time edge detection viewer for Android using OpenCV and OpenGL ES.

## High-Level Features

- [X] **Android Camera Integration:** Display a live camera feed within the app.
- [X] **Real-Time Edge Detection:** Process the camera feed to detect and display edges.
- [ ] **OpenGL Rendering:** Use OpenGL ES to render the processed video stream.
- [X] **Web Viewer:** A simple web page to display a static processed frame.
- [ ] **(Bonus)** Toggle between raw and edge-detected feeds.
- [ ] **(Bonus)** Display FPS and processing time.
- [ ] **(Bonus)** Apply visual effects using OpenGL shaders.
- [ ] **(Bonus)** WebSocket/HTTP endpoint for the web viewer.

## Key Technical Tasks

- [X] **Android:**
    - [X] Set up a new Android project with NDK support.
    - [X] Integrate the camera feed using `TextureView` or `SurfaceTexture`.
    - [X] Manage camera permissions.
- [X] **JNI (Java Native Interface):**
    - [X] Create JNI bindings to pass camera frame data from Java/Kotlin to C++.
    - [X] Define native methods for frame processing.
- [X] **C++ (OpenCV):**
    - [X] Set up OpenCV for the Android NDK.
    - [X] Implement Canny Edge Detection or a Grayscale filter.
    - [X] Return the processed image data back to the Java/Kotlin layer or directly to an OpenGL texture.
- [ ] **OpenGL ES:**
    - [ ] Set up an OpenGL ES 2.0 rendering pipeline.
    - [ ] Render the processed video frames as textures.
    - [ ] Ensure the rendering is performant (10-15 FPS minimum).
- [X] **TypeScript Web Viewer:**
    - [X] Set up a simple TypeScript project.
    - [X] Create an HTML page to display an image.
    - [X] Write TypeScript to update the DOM with a static image and frame statistics.
- [X] **Version Control:**
    - [X] Initialize a Git repository.
    - [X] Maintain a clean commit history with meaningful messages.

## Project Structure

```
/app          # Android (Java/Kotlin) source code
/jni          # C++ source code for OpenCV processing
/gl           # C++ source code for OpenGL rendering
/web          # TypeScript source code for the web viewer
```

## Submission Checklist

- [ ] All "must-have" features are implemented.
- [ ] **Push to Remote Repository:** After completing the project, push your entire project (with its clear commit history) to a *public* GitHub or GitLab repository. This is mandatory for evaluation.
    ```bash
    # Example commands:
    git remote add origin <YOUR_REPOSITORY_URL>
    git branch -M main
    git push -u origin main
    ```
- [ ] The commit history is clean and reflects the development process.
- [ ] The README includes:
    - [ ] Features implemented (Android + Web).
    - [ ] Screenshots or a GIF of the working app.
    - [ ] Setup instructions (NDK, OpenCV dependencies).
    - [ ] A quick explanation of the architecture (JNI, frame flow, TypeScript part).
