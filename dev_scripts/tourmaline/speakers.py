"""Tourmaline: finds the names of speakers ("MOM: Hello!") in the dialogue and marks them with {TM_NAME},
so that the game shows them in the name box. Used by make_german_dialogue.py for the German texts; the English
ones get the mark in the script files."""
import re

EN = '''AMY ANABEL ANNA ANNE ANNOUNCER ARCHIE AUDIENCE AVA AZUMARILL AZURILL BEAUTY BEN BILL BRANDON BRAWLY BRENDAN BRINEY CAPTAIN
CELIO CHANSEY CLEFAIRY CLERK COPYCAT CUBONE DAD DAISY DAN DEZ DOCK DODUO DRAKE ELI ERIK EVE FANS FEAROW FLANNERY GABBY GEB GIA GINA GIRL
GLACIA GRETA GRUNT GUIDE GULPIN GURU HOOTHOOT IAN INTERVIEWER IRIS IVY JAN JAY JED JES JIGGLYPUFF JOHN JON JOY JUAN JUDGE KATE KECLEON KIA
KIM KIRA KIRI KOGA KRABBY LANETTE LEA LEX LIA LIL LILA LISA LIV LIZA LORELEI LOSTELLE LUC LUCY LUKE MACHOKE MACHOP MAN MAREEP MAXIE MAY MC
MEG MEL MEOWTH MIA MIK MIU MOM MUNCHLAX MYA NIDORAN♀ NIDORAN♂ NIDORINO NOLAND NYA OAK ODDISH PALOSSAND PAUL PEEKO PEKACHU PHOEBE PIDGEOT
PIDGEY PIKACHU POLIWRATH PRESIDENT PSYDUCK RAY REFEREE RELI REPORTER RON ROXANNE ROY RYDEL SAILOR SANDYGAST SARA SCOTT SECRETARY SEEDOT SEEL
SELPHY SHROOMISH SIDNEY SKITTY SPEARY SPENSER STEVEN TATE TIA TORI TUCKER TY TYRA UNCLE WALLACE WALLY WANDA WARDEN WATTSON WIGGLYTUFF
WINGULL WINONA YUKI ZIGZAGOON Spectators Spectator Audience Butler'''.split() + [
    'PROF. CEDAR', 'PROF. COZMO', 'MR. BRINEY', 'MR. FUJI', 'MR. STONE', 'CAPT. STERN', 'BLEND MASTER', 'BIG SIS', 'BIG BRO', 'Old man',
    '{STR_VAR_1}', '{PLAYER}', '{RIVAL}']
DE = '''ADRIAN AMY ANNA ANTONIA AZUMARILL AZURILL BEN BRACK BRIX BRUDER DAN DESI DOCK DRAGAN ENECO FANS FELIZIA FLAVIA FROSINA FÜHRER GABBY GINA
GURU HEIKO HOOTHOOT IAN IRIS IVY JAY JED JOHANN JOHN JOY JUAN JULIA JUROR JURY KAMILLO KATE KECLEON KIM KIRA KNILZ COLOSSAND KRABBY LANETTE LEA
LILA LISA LIV LUKAS MAIKE MAMA MAMPFAXO MARC MATROSE MEG MEL MIA MIU MIXMEISTER MODERATOR MYRAPLA ONKEL PAPA PAUL PEEKO PEKACHU PIKACHU RAY
RELI REPORTER REPORTERIN ROY RYDEL SAMURZEL SANKABUH SCHLUPPUCK SCHWESTER SCHÖNHEIT SCOTT SPRECHER SVENJA TIA TORI TROY TY TYRA ULRICH VERKÄUFER
VOLTILAMM WALTER WANDA WASSILI WIBKE WINGULL YUKI ZIGZACHS Publikum Zuschauer'''.split() + [
    'Alter Mann', 'KAPT. BRIGG', 'MR. BRACK', 'MR. TRUMM', 'PROF. KOSMO', 'PROF. ZEDER', '{STR_VAR_1}', '{PLAYER}']
TAG = '{TM_NAME}'
FIRST = r'((?:\{(?!TM_NAME|STR_VAR|PLAYER|RIVAL)[^}]*\})*)'


def names_re(names):
    return '|'.join(re.escape(n) for n in sorted(names, key=len, reverse=True))


EN_START = re.compile(FIRST + '(' + names_re(EN) + '): ')
DE_START = re.compile(FIRST + '(' + names_re(DE) + '): ')
DE_INSIDE = re.compile(r' (?=(?:BEN|SVENJA): )')


def mark_german(text):
    boxes = []
    for box in text.split('\\p'):
        for part in DE_INSIDE.split(box.strip()):   # two speakers in one box get two boxes
            boxes.append(DE_START.sub(lambda m: m.group(1) + TAG + m.group(2) + ': ', part, count=1) if DE_START.match(part) else part)
    return '\\p'.join(boxes)


def mark_english(lines, label_re):
    """changes the .string lines of a script file; returns the number of new marks"""
    count, box, sep = 0, True, None      # sep: (line, position) of the last \n or \l
    fresh = False                        # the box was cut here: its next break is a \n
    text = False
    for n, line in enumerate(lines):
        m = re.match(r'^(\s*\.string\s+")(.*)("\s*)$', line)
        if not m:
            if not line.strip().startswith('tm_de '):
                box, sep, fresh = True, None, False
            continue
        parts = re.split(r'(\\[pnl])', m.group(2))
        for i, part in enumerate(parts):
            if i % 2:
                if part == '\\l' and fresh:
                    parts[i] = part = '\\n'
                    fresh = False
                elif part == '\\n':
                    fresh = False
                box = part == '\\p'
                if box:
                    fresh = False
                sep = (n, i)
                continue
            if not part:
                continue
            s = EN_START.match(part)
            if s and (box or sep):
                if not box:
                    k, j = sep
                    if k == n:
                        parts[j] = '\\p'
                    else:
                        lines[k] = re.sub(r'\\[nl]("\s*)$', r'\\p\1', lines[k])
                    fresh = True
                parts[i] = s.group(1) + TAG + part[len(s.group(1)):]
                count += 1
            box, sep = False, None
        lines[n] = m.group(1) + ''.join(parts) + m.group(3)
    return count
