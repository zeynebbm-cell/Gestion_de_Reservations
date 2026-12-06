// Petit serveur : relie l'interface web aux fichiers texte du programme C
const express = require("express");
const fs = require("fs");
const app = express();

app.use(express.json());
app.use(express.static(__dirname));   // sert interface_simple.html

const FICHIER_SALLES = "tarifs.txt";
const FICHIER_RESERVATIONS = "reservations.txt";

// Dates : le C utilise JJ/MM/AAAA, le HTML utilise AAAA-MM-JJ
const dateVersHtml = d => d.split("/").reverse().join("-");
const dateVersC = d => d.split("-").reverse().join("/");

// Le caractère | sépare les champs dans les fichiers : on l'enlève des textes saisis
const nettoyer = t => String(t).replace(/[|\r\n]/g, " ").trim();

// Lit un fichier et renvoie un tableau de lignes, chaque ligne coupée sur "|"
function lireLignes(fichier) {
  if (!fs.existsSync(fichier)) return [];
  return fs.readFileSync(fichier, "utf8")
    .split("\n")
    .filter(ligne => ligne.trim() !== "")
    .map(ligne => ligne.split("|"));
}

// L'interface demande toutes les données
app.get("/api/donnees", (req, res) => {
  const salles = lireLignes(FICHIER_SALLES).map(c => ({
    nom: c[0],
    capacite: Number(c[1]),
    tarif: Number(c[2]),
    equipements: (c[3] === undefined || c[3] === "-") ? "" : c[3]
  }));

  const reservations = lireLignes(FICHIER_RESERVATIONS).map(c => ({
    id: Number(c[0]),
    nom: c[1],
    salle: c[2],
    date: dateVersHtml(c[3]),
    debut: c[4],
    fin: c[5],
    nb: Number(c[6]),
    tarif: Number(c[7]),
    statut: c[8]
  }));

  res.json({ salles, reservations });
});

// L'interface envoie toutes les données à enregistrer
app.post("/api/donnees", (req, res) => {
  const { salles, reservations } = req.body;

  const lignesSalles = salles.map(s => [
    nettoyer(s.nom),
    s.capacite,
    Number(s.tarif).toFixed(2),
    nettoyer(s.equipements) || "-"      // le C ne sait pas lire un champ vide
  ].join("|"));

  const lignesRes = reservations.map(r => [
    r.id,
    nettoyer(r.nom),
    nettoyer(r.salle),
    dateVersC(r.date),
    r.debut,
    r.fin,
    r.nb,
    Number(r.tarif).toFixed(2),
    r.statut
  ].join("|"));

  fs.writeFileSync(FICHIER_SALLES, lignesSalles.join("\n") + "\n");
  fs.writeFileSync(FICHIER_RESERVATIONS, lignesRes.join("\n") + (lignesRes.length ? "\n" : ""));
  res.json({ ok: true });
});

app.listen(3000, () => {
  console.log("Serveur lancé. Ouvrez : http://localhost:3000/interface_simple.html");
});
