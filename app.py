from flask import Flask, request
import subprocess

app = Flask(__name__)

images = {
"Writers Cafe":"https://images.unsplash.com/photo-1559339352-11d035aa65de",
"Amethyst Cafe":"https://images.unsplash.com/photo-1555992336-cbf3b47d7c0a",
"Cafe Sandy's":"https://images.unsplash.com/photo-1504674900247-0877df9cc836",
"The Brew Room":"https://images.unsplash.com/photo-1528605248644-14dd04022da1",
"Sangeetha Veg":"https://images.unsplash.com/photo-1540189549336-e6e99c3679fe",
"Murugan Idli Shop":"https://images.unsplash.com/photo-1506086679525-9d7f5d3c5a7f",
"Pumpkin Tales":"https://images.unsplash.com/photo-1528605105345-5344ea20e269",
"Benjarong":"https://images.unsplash.com/photo-1528605248644-14dd04022da1",
"Ciclo Cafe":"https://images.unsplash.com/photo-1528605248644-14dd04022da1",
"Madras Square":"https://images.unsplash.com/photo-1528605248644-14dd04022da1",
"Azzuri Bay":"https://images.unsplash.com/photo-1528605248644-14dd04022da1",
"Soy Soi":"https://images.unsplash.com/photo-1528605248644-14dd04022da1"
}

@app.route("/")
def home():
    return open("index.html").read()

@app.route("/recommend", methods=["POST"])
def recommend():

    area = request.form["area"]
    mood = request.form["mood"]

    result = subprocess.check_output(["recommend", area, mood]).decode()

    restaurants = result.strip().split("\n")

    cards=""

    for r in restaurants:

        img = images.get(r,"https://images.unsplash.com/photo-1504674900247-0877df9cc836")

        cards += f"""
        <div class='card'>
        <img src="{img}">
        <h3>{r}</h3>
        <p>Ambience suitable for {mood} mood in {area}</p>
        </div>
        """

    return f"""
    <html>
    <head>

    <link href="https://fonts.googleapis.com/css2?family=Poppins:wght@300;500&display=swap" rel="stylesheet">

    <style>

    body{{
    font-family:Poppins;
    background:#f3f4f6;
    padding:40px;
    }}

    .grid{{
    display:grid;
    grid-template-columns:repeat(auto-fit,minmax(250px,1fr));
    gap:20px;
    }}

    .card{{
    background:white;
    border-radius:12px;
    overflow:hidden;
    box-shadow:0 5px 20px rgba(0,0,0,0.1);
    }}

    img{{
    width:100%;
    height:180px;
    object-fit:cover;
    }}

    h3{{padding:10px}}

    p{{padding:0 10px 15px}}

    </style>

    </head>

    <body>

    <h2>Recommended Restaurants</h2>

    <div class="grid">

    {cards}

    </div>

    </body>
    </html>
    """

app.run(debug=True)