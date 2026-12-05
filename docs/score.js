const SCORE_KEY = "plateforme_defis_score";

function ScoreTotal() {
  const val = localStorage.getItem(SCORE_KEY);
  const n = parseInt(val, 10);
  return Number.isNaN(n) ? 0 : n;
}

function Points(gain) {
  const ajout = parseInt(gain, 10);
  const delta = Number.isNaN(ajout) ? 0 : ajout;
  const nouveau = ScoreTotal() + delta;
  localStorage.setItem(SCORE_KEY, String(nouveau));
  majScoreAffichage();
  return nouveau;
}

function reinitialiserScore() {
  localStorage.setItem(SCORE_KEY, "0");
  majScoreAffichage();
}

function majScoreAffichage() {
  const total = ScoreTotal();
  const elGlobal = document.getElementById("score-global");
  if (elGlobal) elGlobal.textContent = "Score total : " + total + " pts";
  const elIndex = document.getElementById("score-total");
  if (elIndex) elIndex.textContent = total + " pts";
}

document.addEventListener("DOMContentLoaded", majScoreAffichage);
