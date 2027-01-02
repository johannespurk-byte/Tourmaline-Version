// Tourmaline: the open pocket of the bag. Included by src/item_menu.c, where it stands in for the
// ListMenu. Items lie in cells, five in a row; TMs are a list with their moves. The place in the
// pocket is gBagPosition.scrollPosition (always the start of a row) + cursorPosition, as before.
// The pictures come from make_bag.py: below row 20 the map has the pieces to copy.

#define CELLS_LEFT    10  // in tiles
#define CELLS_TOP     3
#define GRID_COLUMNS  5
#define GRID_ROWS     3
#define LIST_ROWS     6
#define CELL_COUNT    (GRID_COLUMNS * GRID_ROWS)
#define TAG_CELL_ICON 5400 // and the following ones

static EWRAM_DATA struct
{
    u16 top, cursor, total;
    u16 items[CELL_COUNT];      // what the icon of this cell shows; 0xFFFF = nothing yet
    u8 sprites[CELL_COUNT];
    u8 party[PARTY_SIZE];
    u8 big;                     // the large one on the stage
    u8 bigCell;
    u8 timer;
    bool8 grey;                 // a menu is open
} sGrid = {0};

static bool32 IsListPocket(void)
{
    return gBagPosition.pocket == POCKET_TM_HM;
}

static u32 GridColumns(void)
{
    return IsListPocket() ? 1 : GRID_COLUMNS;
}

static u32 GridShown(void)
{
    return IsListPocket() ? LIST_ROWS : CELL_COUNT;
}

static u32 GridPlace(void)
{
    return sGrid.top + sGrid.cursor;
}

// The icon of item n always belongs to the same sprite, so a row that stays only has to move.
static u32 CellOf(u32 n)
{
    return n % CELL_COUNT;
}

static void CopyPiece(u32 x, u32 y, u32 width, u32 height, u32 fromX, u32 palette)
{
    u16 *map = (u16 *)gBagMenu->tilemapBuffer;
    u32 row, column;

    for (row = 0; row < height; row++)
    {
        for (column = 0; column < width; column++)
            map[(y + row) * 32 + x + column] = (map[(20 + row) * 32 + fromX + column] & 0xFFF) | palette << 12;
    }
}

static void DrawCells(void)
{
    u32 i, n;

    if (IsListPocket())
    {
        for (i = 0; i < LIST_ROWS; i++)
        {
            n = sGrid.top + i;
            if (n < sGrid.total)
                CopyPiece(CELLS_LEFT, CELLS_TOP + i * 2, 20, 2, 10, i == sGrid.cursor ? 3 : n == gBagMenu->toSwapPos ? 2 : 0);
            else
                SetTilesPalette(CELLS_LEFT, CELLS_TOP + i * 2, 20, 2, 15); // nothing: made empty below
        }
        for (i = min(LIST_ROWS, sGrid.total - sGrid.top) * 2; i < LIST_ROWS * 2; i++)
            CopyPiece(CELLS_LEFT, CELLS_TOP + i, 20, 1, 0, 0), CopyPiece(CELLS_LEFT, CELLS_TOP + i, 20, 1, 8, 0);
    }
    else
    {
        for (i = 0; i < CELL_COUNT; i++)
        {
            n = sGrid.top + i;
            CopyPiece(CELLS_LEFT + i % GRID_COLUMNS * 4, CELLS_TOP + i / GRID_COLUMNS * 4, 4, 4, n < sGrid.total ? 0 : 4,
                      i == sGrid.cursor ? 3 : n == gBagMenu->toSwapPos && n < sGrid.total ? 2 : 0);
        }
    }
    ScheduleBgCopyTilemapToVram(2);
}

static void PrintCells(void)
{
    u32 i, n;

    FillWindowPixelBuffer(WIN_ITEM_LIST, PIXEL_FILL(0));
    for (i = 0; i < GridShown(); i++)
    {
        struct ItemSlot slot;

        n = sGrid.top + i;
        if (n >= sGrid.total)
            break;
        if (IsListPocket())
        {
            if (sListBuffer1->subBuffers[n].id == LIST_CANCEL)
                BagMenu_Print(WIN_ITEM_LIST, FONT_NARROW, gText_CloseBag, 10, i * 16, 0, 0, TEXT_SKIP_DRAW, COLORID_GRAY_CURSOR);
            else
            {
                u32 type;

                slot = GetBagItemIdAndQuantity(gBagPosition.pocket, n);
                type = GetMoveType(ItemIdToBattleMoveId(slot.itemId));
                BagMenu_Print(WIN_ITEM_LIST, FONT_NARROW, sListBuffer1->subBuffers[n].name, 10, i * 16, 0, 0, TEXT_SKIP_DRAW, COLORID_NORMAL);
                BagMenu_Print(WIN_ITEM_LIST, FONT_SMALL, sTypeNames[type], GetStringRightAlignXOffset(FONT_SMALL, sTypeNames[type], 153), i * 16, 0, 0, TEXT_SKIP_DRAW, COLORID_GRAY_CURSOR);
            }
            continue;
        }
        if (sListBuffer1->subBuffers[n].id == LIST_CANCEL)
        {
            BagMenu_Print(WIN_ITEM_LIST, FONT_NORMAL, COMPOUND_STRING("{B_BUTTON}"), i % GRID_COLUMNS * 32 + 12, i / GRID_COLUMNS * 32 + 8, 0, 0, TEXT_SKIP_DRAW, COLORID_GRAY_CURSOR);
            continue;
        }
        slot = GetBagItemIdAndQuantity(gBagPosition.pocket, n);
        if (gBagPosition.pocket != POCKET_KEY_ITEMS && !GetItemImportance(slot.itemId))
        {
            ConvertIntToDecimalStringN(gStringVar1, slot.quantity, STR_CONV_MODE_LEFT_ALIGN, MAX_ITEM_DIGITS);
            BagMenu_Print(WIN_ITEM_LIST, FONT_SMALL, gStringVar1, i % GRID_COLUMNS * 32 + GetStringRightAlignXOffset(FONT_SMALL, gStringVar1, 28), i / GRID_COLUMNS * 32 + 17, 0, 0, TEXT_SKIP_DRAW, COLORID_NORMAL);
        }
        else if (gSaveBlock1Ptr->registeredItem != ITEM_NONE && gSaveBlock1Ptr->registeredItem == slot.itemId)
        {
            BlitBitmapToWindow(WIN_ITEM_LIST, sRegisteredSelect_Gfx, i % GRID_COLUMNS * 32 + 4, i / GRID_COLUMNS * 32 + 17, 24, 16);
        }
    }
    if (sGrid.total > GridShown()) // the bar at the right edge
    {
        u32 rows = (sGrid.total + GridColumns() - 1) / GridColumns(), shown = GridShown() / GridColumns();
        u32 height = max(8, 94 * shown / rows);

        FillWindowPixelRect(WIN_ITEM_LIST, PIXEL_FILL(3), 158, 1, 2, 94);
        FillWindowPixelRect(WIN_ITEM_LIST, PIXEL_FILL(15), 158, 1 + (94 - height) * (sGrid.top / GridColumns()) / max(1, rows - shown), 2, height);
    }
    PutWindowTilemap(WIN_ITEM_LIST);
    CopyWindowToVram(WIN_ITEM_LIST, COPYWIN_GFX);
    ScheduleBgCopyTilemapToVram(0);
}

// ---------------------------------------------------------------- the icons

static const union AffineAnimCmd sAffine_Big[] =
{
    AFFINEANIMCMD_FRAME(0x100, 0x100, 0, 0), // pops up
    AFFINEANIMCMD_FRAME(0x30, 0x30, 0, 6),
    AFFINEANIMCMD_FRAME(-0x10, -0x10, 0, 2),
    AFFINEANIMCMD_END,
};
static const union AffineAnimCmd *const sAffines_Big[] = {sAffine_Big};

static void FreeCell(u32 cell)
{
    if (sGrid.sprites[cell] != SPRITE_NONE)
    {
        DestroySprite(&gSprites[sGrid.sprites[cell]]);
        sGrid.sprites[cell] = SPRITE_NONE;
    }
    if (sGrid.items[cell] != 0xFFFF)
    {
        FreeSpriteTilesByTag(TAG_CELL_ICON + cell);
        FreeSpritePaletteByTag(TAG_CELL_ICON + cell);
        sGrid.items[cell] = 0xFFFF;
    }
}

static void FreeBig(void)
{
    if (sGrid.big != SPRITE_NONE)
    {
        FreeSpriteOamMatrix(&gSprites[sGrid.big]);
        DestroySprite(&gSprites[sGrid.big]);
        sGrid.big = SPRITE_NONE;
    }
}

static enum Item ItemAt(u32 n)
{
    return sListBuffer1->subBuffers[n].id == LIST_CANCEL ? ITEM_LIST_END : GetBagItemId(gBagPosition.pocket, n);
}

static void LoadCell(u32 n)
{
    u32 cell = CellOf(n), item = ItemAt(n);

    if (sGrid.items[cell] == item)
        return;
    if (sGrid.bigCell == cell)
        FreeBig();
    FreeCell(cell);
    sGrid.sprites[cell] = AddItemIconSprite(TAG_CELL_ICON + cell, TAG_CELL_ICON + cell, item);
    if (sGrid.sprites[cell] >= MAX_SPRITES)
    {
        sGrid.sprites[cell] = SPRITE_NONE;
        return;
    }
    sGrid.items[cell] = item;
    gSprites[sGrid.sprites[cell]].oam.priority = 2;
    gSprites[sGrid.sprites[cell]].subpriority = 2;
    gSprites[sGrid.sprites[cell]].y2 = -6; // falls into its place
    gSprites[sGrid.sprites[cell]].invisible = IsListPocket();
}

static void ShowBig(void)
{
    u32 cell = CellOf(GridPlace());
    struct Sprite *sprite;

    FreeBig();
    LoadCell(GridPlace());
    sGrid.bigCell = cell;
    if (sGrid.sprites[cell] == SPRITE_NONE)
        return;
    sGrid.big = CopySprite(&gSprites[sGrid.sprites[cell]], 40, 66, 1);
    if (sGrid.big >= MAX_SPRITES)
    {
        sGrid.big = SPRITE_NONE;
        return;
    }
    sprite = &gSprites[sGrid.big];
    sprite->invisible = FALSE;
    sprite->oam.priority = 2;
    sprite->oam.affineMode = ST_OAM_AFFINE_DOUBLE;
    sprite->affineAnims = sAffines_Big;
    sprite->x2 = sprite->y2 = 0;
    CalcCenterToCornerVec(sprite, sprite->oam.shape, sprite->oam.size, sprite->oam.affineMode);
    InitSpriteAffineAnim(sprite);
}

static void PlaceCells(void)
{
    u32 i;
    bool8 seen[CELL_COUNT] = {0};

    for (i = 0; i < CELL_COUNT && sGrid.top + i < sGrid.total && !IsListPocket(); i++)
    {
        u32 cell = CellOf(sGrid.top + i);

        if (sGrid.sprites[cell] == SPRITE_NONE || sGrid.items[cell] != ItemAt(sGrid.top + i))
            continue;
        seen[cell] = TRUE;
        gSprites[sGrid.sprites[cell]].x = CELLS_LEFT * 8 + i % GRID_COLUMNS * 32 + 20; // the picture is in the top left 24x24 of 32x32
        gSprites[sGrid.sprites[cell]].y = CELLS_TOP * 8 + i / GRID_COLUMNS * 32 + 19;
    }
    for (i = 0; i < CELL_COUNT; i++)
    {
        if (sGrid.sprites[i] != SPRITE_NONE)
            gSprites[sGrid.sprites[i]].invisible = !seen[i];
    }
}

// who can learn the move of this TM: they hop
static void ShowLearners(void)
{
    u32 i;
    enum Move move = MOVE_NONE;

    for (i = 0; i < PARTY_SIZE; i++)
    {
        if (sGrid.party[i] != SPRITE_NONE)
        {
            FreeSpriteOamMatrix(&gSprites[sGrid.party[i]]);
            FreeAndDestroyMonIconSprite(&gSprites[sGrid.party[i]]);
            sGrid.party[i] = SPRITE_NONE;
        }
    }
    if (!IsListPocket() || ItemAt(GridPlace()) == ITEM_LIST_END || sGrid.grey)
        return;
    move = ItemIdToBattleMoveId(ItemAt(GridPlace()));
    for (i = 0; i < gPartiesCount[B_TRAINER_PLAYER]; i++)
    {
        struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][i];
        enum Species species = GetMonData(mon, MON_DATA_SPECIES_OR_EGG);
        bool32 able = species != SPECIES_EGG && CanLearnTeachableMove(species, move) && !MonKnowsMove(mon, move);
        struct Sprite *sprite;
        u32 id;

        LoadMonIconPalette(species);
        id = CreateMonIcon(species, SpriteCallbackDummy, 152 + i * 15, 125, 1, GetMonData(mon, MON_DATA_PERSONALITY));
        if (id >= MAX_SPRITES)
            continue;
        sGrid.party[i] = id;
        sprite = &gSprites[id];
        sprite->data[7] = able;
        sprite->oam.priority = 1;
        sprite->oam.affineMode = ST_OAM_AFFINE_NORMAL;
        sprite->oam.matrixNum = AllocOamMatrix();
        SetOamMatrix(sprite->oam.matrixNum, 0x200, 0, 0, 0x200);
        sprite->oam.objMode = able ? ST_OAM_OBJ_NORMAL : ST_OAM_OBJ_BLEND;
    }
}

static void BagGrid_Frame(void)
{
    u32 i, loaded = 0;

    if (sListBuffer1 == NULL || sGrid.total == 0)
        return;
    sGrid.timer++;
    if (!IsListPocket())
    {
        for (i = 0; i < CELL_COUNT && sGrid.top + i < sGrid.total && loaded < 2; i++)
        {
            if (sGrid.items[CellOf(sGrid.top + i)] != ItemAt(sGrid.top + i))
            {
                LoadCell(sGrid.top + i);
                loaded++;
            }
        }
        if (loaded)
            PlaceCells();
    }
    for (i = 0; i < CELL_COUNT; i++)
    {
        if (sGrid.sprites[i] != SPRITE_NONE)
        {
            struct Sprite *sprite = &gSprites[sGrid.sprites[i]];

            if (sprite->y2 < 0 && i != CellOf(GridPlace()))
                sprite->y2 += 2;
            else if (i == CellOf(GridPlace()))
                sprite->y2 = -(gSineTable[sGrid.timer * 4 % 128] >> 6);
        }
    }
    if (sGrid.big != SPRITE_NONE)
        gSprites[sGrid.big].y2 = gSineTable[sGrid.timer * 2 % 256] / 90;
    for (i = 0; i < PARTY_SIZE; i++)
    {
        if (sGrid.party[i] != SPRITE_NONE && gSprites[sGrid.party[i]].data[7])
            gSprites[sGrid.party[i]].y2 = -(gSineTable[(sGrid.timer * 4 + i * 16) % 128] >> 6);
    }
}

// ---------------------------------------------------------------- in place of the ListMenu

static void GridChosen(bool32 first)
{
    DrawCells();
    if (gBagMenu->toSwapPos == NOT_SWAPPING)
    {
        ShowBig();
        PlaceCells();
        ShowLearners();
        if (!gBagMenu->inhibitItemDescriptionPrint)
            PrintItemDescription(sListBuffer1->subBuffers[GridPlace()].id);
    }
    else
    {
        PlaceCells();
    }
}

static void SetPlace(u32 n)
{
    u32 columns = GridColumns(), rows = GridShown() / columns, row = n / columns, top = sGrid.top / columns;

    if (row < top)
        top = row;
    else if (row >= top + rows)
        top = row - rows + 1;
    sGrid.top = top * columns;
    sGrid.cursor = n - sGrid.top;
}

static u32 BagGrid_Init(u32 scroll, u32 cursor)
{
    u32 i;

    sGrid.total = gBagMenu->numItemStacks[gBagPosition.pocket];
    sGrid.grey = FALSE;
    for (i = 0; i < CELL_COUNT; i++)
    {
        u32 n = sGrid.items[i];

        if (n != 0xFFFF && IsListPocket())
            FreeBig(), FreeCell(i);
    }
    sGrid.top = scroll - scroll % GridColumns();
    SetPlace(sGrid.total == 0 ? 0 : min(scroll + cursor, sGrid.total - 1));
    gBagPosition.scrollPosition[gBagPosition.pocket] = sGrid.top;
    gBagPosition.cursorPosition[gBagPosition.pocket] = sGrid.cursor;
    PrintCells();
    GridChosen(TRUE);
    return 0;
}

static void BagGrid_Reset(void) // when the bag opens; all sprites are gone
{
    memset(&sGrid, 0, sizeof(sGrid));
    memset(sGrid.items, 0xFF, sizeof(sGrid.items));
    memset(sGrid.sprites, SPRITE_NONE, sizeof(sGrid.sprites));
    memset(sGrid.party, SPRITE_NONE, sizeof(sGrid.party));
    sGrid.big = SPRITE_NONE;
    SetGpuReg(REG_OFFSET_BLDCNT, BLDCNT_TGT2_ALL);
    SetGpuReg(REG_OFFSET_BLDALPHA, BLDALPHA_BLEND(5, 11));
}

static void BagGrid_Destroy(u16 *scroll, u16 *cursor)
{
    if (scroll != NULL)
        *scroll = sGrid.top;
    if (cursor != NULL)
        *cursor = sGrid.cursor;
}

static void BagGrid_HideAll(void) // before the next pocket
{
    u32 i;

    FreeBig();
    for (i = 0; i < CELL_COUNT; i++)
        FreeCell(i);
    sGrid.total = 0;
    for (i = 0; i < PARTY_SIZE; i++)
    {
        if (sGrid.party[i] != SPRITE_NONE)
            gSprites[sGrid.party[i]].invisible = TRUE;
    }
}

static void BagGrid_GetPlace(u16 *scroll, u16 *cursor)
{
    *scroll = sGrid.top;
    *cursor = sGrid.cursor;
}

static void BagGrid_Move(s32 n)
{
    u32 top = sGrid.top;

    if (n == GridPlace())
        return;
    SetPlace(n);
    if (top != sGrid.top)
        PrintCells();
    PlaySE(SE_SELECT);
    GridChosen(FALSE);
}

static s32 BagGrid_ProcessInput(void)
{
    s32 place = GridPlace(), columns = GridColumns(), last = sGrid.total - 1;

    if (JOY_NEW(A_BUTTON))
        return sListBuffer1->subBuffers[place].id;
    if (JOY_NEW(B_BUTTON))
        return LIST_CANCEL;
    if (JOY_REPEAT(DPAD_UP))
        BagGrid_Move(place >= columns ? place - columns : JOY_NEW(DPAD_UP) ? last : place);
    else if (JOY_REPEAT(DPAD_DOWN))
        BagGrid_Move(place + columns <= last ? place + columns : place / columns < last / columns ? last : JOY_NEW(DPAD_DOWN) ? place % columns : place);
    else if (columns > 1 && JOY_REPEAT(DPAD_LEFT) && place > 0)
        BagGrid_Move(place - 1);
    else if (columns > 1 && JOY_REPEAT(DPAD_RIGHT) && place < last)
        BagGrid_Move(place + 1);
    return LIST_NOTHING_CHOSEN;
}

// left and right go on to the next pocket there
static bool32 BagGrid_AtEdge(bool32 right)
{
    u32 columns = GridColumns();

    if (gBagMenu->toSwapPos != NOT_SWAPPING)
        return FALSE;
    return columns == 1 || (right ? sGrid.cursor % columns == columns - 1 || GridPlace() + 1 >= sGrid.total : sGrid.cursor % columns == 0);
}
