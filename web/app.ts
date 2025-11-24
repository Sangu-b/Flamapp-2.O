document.addEventListener("DOMContentLoaded", () => {
    const imageElement = document.getElementById("processed-image") as HTMLImageElement;
    const fpsElement = document.getElementById("fps");
    const resolutionElement = document.getElementById("resolution");

    // Function to update the stats
    const updateStats = (fps: number, resolution: string) => {
        if (fpsElement) {
            fpsElement.textContent = fps.toString();
        }
        if (resolutionElement) {
            resolutionElement.textContent = resolution;
        }
    };

    // Set a default image and stats
    if (imageElement) {
        imageElement.src = "placeholder.png";
    }
    updateStats(15, "640x480");
});
