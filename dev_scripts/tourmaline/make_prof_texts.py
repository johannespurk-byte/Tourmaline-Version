#!/usr/bin/env python3
"""Tourmaline: the texts of PROF. ZEDER's scene (data/text/birch_speech.inc), in English and German.

Every entry is a list of text boxes; the script wraps each box to the width of the message box
(\\n for the first break, \\l after that). A box may force a break with a newline.
Run from the repository root.
"""
import os, re, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from desc_common import text_width

WIDTH = 208
WIDE = {'PLAYER': 'XXXXXXX', 'KUN': '', 'UP_ARROW': 'W', 'DOWN_ARROW': 'W', 'LEFT_ARROW': 'W',
        'RIGHT_ARROW': 'W', 'A_BUTTON': 'WW'}

TEXTS = {
    'Welcome': (
        ["Ah, there you are! Forgive me, I lost track of time again. Sunsets do that to me.",
         "Welcome to the world of POKéMON!",
         "My name is CEDAR, but everyone around here just calls me the POKéMON PROFESSOR.",
         "And this is the ETERNIA region: green hills, wild coasts, and an old story around every corner.",
         "This terrace belongs to my LAB. It has the finest view in all of ETERNIA, if you ask me."],
        ["Ah, da bist du ja! Verzeih, ich habe wieder die Zeit vergessen. Beim Sonnenuntergang passiert mir das ständig.",
         "Willkommen in der Welt der POKéMON!",
         "Ich heiße ZEDER, aber hier nennen mich alle nur den POKéMON-PROFESSOR.",
         "Und das hier ist die ETERNIA-Region: grüne Hügel, wilde Küsten und an jeder Ecke eine alte Geschichte.",
         "Diese Terrasse gehört zu meinem LABOR. Wenn du mich fragst, hat sie die schönste Aussicht in ganz ETERNIA."]),
    'MainSpeech': (
        ["This is MAREEP, my oldest partner. Here in ETERNIA, it carries the night sky in its wool.",
         "POKéMON live all over ETERNIA: in tall grass, in deep lakes, high up in the mountains and even in the cities.",
         "Some people play with them, some work with them… and some travel with them and battle side by side.",
         "I have studied them all my life, and they still surprise me every single day. That is the best part of my job."],
        ["Das ist VOLTILAMM, mein ältester Partner. Hier in ETERNIA trägt es den Nachthimmel in seiner Wolle.",
         "POKéMON leben überall in ETERNIA: im hohen Gras, in tiefen Seen, hoch oben in den Bergen und sogar in den Städten.",
         "Manche spielen mit ihnen, manche arbeiten mit ihnen… und manche reisen mit ihnen und kämpfen Seite an Seite.",
         "Ich erforsche sie schon mein ganzes Leben, und trotzdem überraschen sie mich jeden Tag. Das ist das Schönste an meiner Arbeit."]),
    'Legend': (
        ["Look, the sun is gone. Do you see the crystal glowing on the hill over there?",
         "That is the TOURMALINE. The old tales say it fell from the stars on a silent night, long, long ago.",
         "When the shadow ETERNATUS rose and the Darkest Day began, the heroes ZACIAN and ZAMAZENTA stood against it.",
         "CALYREX, the king of the land, gave them the crystal's power. Together they drove the shadow back into the earth.",
         "Since then, ETERNATUS has slept deep below ETERNIA… and the crystal has kept watch.",
         "But lately it flickers at night. And MAREEP keeps staring at the hill, too.",
         "Something is stirring. I can feel it in my old bones. And I mean to find out what it is."],
        ["Sieh nur, die Sonne ist weg. Siehst du den Kristall, der dort drüben auf dem Hügel leuchtet?",
         "Das ist der TURMALIN. Die alten Sagen erzählen, dass er vor langer, langer Zeit in einer stillen Nacht von den Sternen fiel.",
         "Als der Schatten ENDYNALOS erwachte und der Dunkelste Tag begann, stellten sich ihm die Helden ZACIAN und ZAMAZENTA entgegen.",
         "CORONOSPA, der König des Landes, gab ihnen die Kraft des Kristalls. Gemeinsam trieben sie den Schatten zurück in die Erde.",
         "Seitdem schläft ENDYNALOS tief unter ETERNIA… und der Kristall hält Wache.",
         "Doch in letzter Zeit flackert er nachts. Und auch VOLTILAMM starrt immerzu zum Hügel.",
         "Da regt sich etwas. Das spüre ich in meinen alten Knochen. Und ich will herausfinden, was es ist."]),
    'AndYouAre': (
        ["Oh dear, listen to me rambling on!",
         "Enough about an old man and his stories. Who are you?"],
        ["Ach je, jetzt rede ich schon wieder wie ein Wasserfall!",
         "Genug von einem alten Mann und seinen Geschichten. Wer bist du denn?"]),
    'BoyOrGirl': (
        ["Step into the light, so I can get a good look at you!",
         "{UP_ARROW}{DOWN_ARROW} choose  {LEFT_ARROW}{RIGHT_ARROW} change\nA done or roll the dice"],
        ["Tritt ins Licht, damit ich dich richtig sehen kann!",
         "{UP_ARROW}{DOWN_ARROW} wählen  {LEFT_ARROW}{RIGHT_ARROW} ändern\nA fertig oder würfeln"]),
    'LookOk': (
        ["Splendid! Do you want to look like this?"],
        ["Großartig! Möchtest du so aussehen?"]),
    'LookAgain': (
        ["No hurry. Take your time!"],
        ["Keine Eile. Lass dir ruhig Zeit!"]),
    'WhatsYourName': (
        ["Wonderful, that suits you!", "Now, what's your name?"],
        ["Wunderbar, das steht dir!", "Und wie heißt du?"]),
    'SoItsPlayer': (
        ["So it's {PLAYER}{KUN}?"],
        ["Du heißt also {PLAYER}{KUN}?"]),
    'YourePlayer': (
        ["{PLAYER}{KUN}! What a fine name.",
         "Ah, now I remember! You're the one moving to LITTLEROOT, my hometown! We'll be neighbours!",
         "You know… when you stepped into the light just now, the TOURMALINE flickered.",
         "Maybe it's nothing. Maybe an old man is seeing things. But I have a feeling the two of you will meet."],
        ["{PLAYER}{KUN}! Ein schöner Name.",
         "Ah, jetzt weiß ich es wieder! Du ziehst nach WURZELHEIM, in meine Heimatstadt! Dann sind wir ja Nachbarn!",
         "Weißt du… als du eben ins Licht getreten bist, hat der TURMALIN geflackert.",
         "Vielleicht ist es nichts. Vielleicht sieht ein alter Mann Gespenster. Aber ich glaube, ihr zwei werdet euch begegnen."]),
    'AreYouReady': (
        ["Well then, {PLAYER}{KUN}! Your very own POKéMON legend is about to begin!",
         "All across ETERNIA, POKéMON, rivals and new friends are waiting for you.",
         "And somewhere out there, the two halves of the TOURMALINE are waiting to be found.",
         "Drop by my LAB once you've settled in. Something tells me we'll meet again very soon.",
         "Off you go! Your adventure starts now!"],
        ["Also dann, {PLAYER}{KUN}! Deine ganz eigene POKéMON-Legende beginnt jetzt!",
         "In ganz ETERNIA warten POKéMON, Rivalen und neue Freunde auf dich.",
         "Und irgendwo da draußen warten die zwei Hälften des TURMALIN darauf, gefunden zu werden.",
         "Komm in meinem LABOR vorbei, wenn du dich eingelebt hast. Ich habe das Gefühl, wir sehen uns schon bald wieder.",
         "Auf geht's! Dein Abenteuer beginnt jetzt!"]),
}
# entries that end with a question or a menu keep their last box open (no \p at the end)
OPEN_END = {'AndYouAre', 'BoyOrGirl', 'LookOk', 'WhatsYourName', 'SoItsPlayer', 'LookAgain'}


def width(s):
    return text_width(re.sub(r'\{(\w+)\}', lambda m: WIDE.get(m.group(1), 'WW'), s))


def greedy(words, limit):
    lines, cur = [], ''
    for w in words:
        cand = (cur + ' ' + w) if cur else w
        if cur and width(cand) > limit:
            lines.append(cur)
            cur = w
        else:
            cur = cand
    lines.append(cur)
    return lines


def wrap_box(box):
    """Wraps each part with as few lines as possible, then evens out their lengths."""
    lines = []
    for part in box.split('\n'):
        words = part.split()
        n = len(greedy(words, WIDTH))
        for limit in range(120, WIDTH + 1, 2):
            best = greedy(words, limit)
            if len(best) == n and all(width(l) <= WIDTH for l in best):
                break
        lines += best
    for l in lines:
        if width(l) > WIDTH:
            raise SystemExit('too wide: ' + l)
    return lines


def entry(label, boxes, open_end):
    out = ['%s::' % label]
    for bi, box in enumerate(boxes):
        lines = wrap_box(box)
        last_box = bi == len(boxes) - 1
        for li, l in enumerate(lines):
            if li < len(lines) - 1:
                end = '\\n' if li == 0 else '\\l'
            elif not last_box:
                end = '\\p'
            else:
                end = '$' if open_end else '\\p$'
            out.append('\t.string "%s%s"' % (l.replace('"', '\\"'), end))
    return '\n'.join(out) + '\n'


def main():
    en, de = [], []
    for key, (e, d) in TEXTS.items():
        en.append(entry('gText_Birch_' + key, e, key in OPEN_END))
        de.append(entry('gText_Birch_' + key + '_DE', d, key in OPEN_END))
    head = '@ Tourmaline: PROF. ZEDER (English: PROF. CEDAR). Generated by dev_scripts/tourmaline/make_prof_texts.py.\n\n'
    open('data/text/birch_speech.inc', 'w', encoding='utf-8').write(
        head + '\n'.join(en) + '\n@ German versions (picked in main_menu.c by the chosen language)\n\n' + '\n'.join(de))
    print('professor texts written')


if __name__ == '__main__':
    main()
