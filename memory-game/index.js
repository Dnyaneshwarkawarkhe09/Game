// wait until DOM loads
document.addEventListener("DOMContentLoaded", () => {

    let selectedTheme = "emoji";

    // select theme
    document.querySelectorAll(".nav-item").forEach(item => {
        item.addEventListener("click", function () {

            selectedTheme = this.getAttribute("data-theme");

            document.querySelectorAll(".nav-item")
                .forEach(n => n.classList.remove("active"));

            this.classList.add("active");
        });
    });

    // start game
    document.getElementById("playBtn")
        .addEventListener("click", function () {

        let players = document.getElementById("players").value;

        document.body.style.opacity = "0.5";

        setTimeout(() => {
            // 🔥 CHANGE HERE (screen.html)
            window.location.href =
                `screen.html?theme=${selectedTheme}&players=${players}`;
        }, 200);
    });

});