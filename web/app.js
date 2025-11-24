"use strict";
document.addEventListener("DOMContentLoaded", function () {
    var imageElement = document.getElementById("processed-image");
    var fpsElement = document.getElementById("fps");
    var resolutionElement = document.getElementById("resolution");
    // Function to update the stats
    var updateStats = function (fps, resolution) {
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
