document.addEventListener("DOMContentLoaded", () => {

    let params = new URLSearchParams(window.location.search);
    let theme = params.get("theme") || "emoji";
    let players = parseInt(params.get("players")) || 1;

    let first = null;
    let lock = false;

    initGame();

    function initGame(){
        fetch(`/cgi-bin/game.cgi?reset=1&players=${players}`);
        createBoard();
        createScore();
    }

    function createBoard(){
        let board = document.getElementById("board");

        if (!board) return; // safety

        for(let i=0;i<20;i++){
            let card = document.createElement("div");
            card.className="card";
            card.innerText="?";

            card.addEventListener("click", () => flip(card, i));

            board.appendChild(card);
        }
    }

    function createScore(){
        let score = document.getElementById("score");

        if (!score) return;

        for(let i=0;i<players;i++){
            let p=document.createElement("div");
            p.id="p"+i;
            p.className="player";
            p.innerText=`Player ${i+1}: 0`;
            score.appendChild(p);
        }
    }

 function initGame(){
    fetch(`/cgi-bin/game.cgi?reset=1&players=${players}`);
    createBoard();
    createScore();
}

function flip(card, index){

    if(lock || card.innerText !== "?") return;

    fetch(`/cgi-bin/game.cgi?card=${index}`)
    .then(res => res.json())
    .then(data => {

        card.innerHTML = `<img src="img/${theme}/image${data.value}.png">`;

        document.getElementById("message").innerText = data.msg;

        if(!first){
            first = card;
        } else {
            lock = true;
            let second = card;

            if(data.match){
                first = null;
                lock = false;
            } else {
                setTimeout(() => {
                    first.innerText = "?";
                    second.innerText = "?";

                    first = null;
                    lock = false;
                }, 800);
            }

            updateScore(data.status);
        }
    })
    .catch(() => {
        lock = false;
        first = null;
    });

}
    function updateScore(status){

        let parts=status.split("|");

        for(let i=0;i<parts.length-1;i++){
            let el = document.getElementById("p"+i);
            if(el) el.innerText=parts[i+1];
        }

        let match = status.match(/Player (\d+)/);
        if (!match) return;

        let current = match[1] - 1;

        document.querySelectorAll(".player")
            .forEach(p=>p.classList.remove("active"));

        let active = document.getElementById("p"+current);
        if(active) active.classList.add("active");
    }

});