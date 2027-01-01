// Tests purs de NkRefView, NkRefBoard et NkRefFile.
// Aucun fichier disque et aucune fenêtre ne sont utilisés.

#include "NkRef/NkRefFile.h"

#include <cmath>
#include <cstdio>

using namespace nkref;
using namespace nkentseu;
using namespace nkentseu::math;

static bool Near(float32 a, float32 b, float32 epsilon = 0.001f) {
    return std::fabs(a - b) <= epsilon;
}

static int total = 0;
static int failures = 0;

// Affiche le résultat de chaque propriété vérifiée.
static void Check(const char *name, bool condition) {
    ++total;
    std::printf("%02d - %s : %s\n",
                total, name, condition ? "OK" : "ECHEC");
    if (!condition)
        ++failures;
}

int main() {
    // ============================================================
    // 1. TESTS DE LA VUE
    // ============================================================

    NkRefView view;

    view.Reset();
    Check("Vue : centre X initial", Near(view.center.x, 0.0f));
    Check("Vue : centre Y initial", Near(view.center.y, 0.0f));
    Check("Vue : zoom initial", Near(view.zoom, 1.0f));

    view.center = {12.0f, -8.0f};
    view.zoom = 2.5f;

    const NkVec2f viewport{800.0f, 600.0f};
    const NkVec2f pixel{230.0f, 410.0f};

    NkVec2f world = view.PixelToWorld(pixel, viewport);
    NkVec2f pixelBack = view.WorldToPixel(world, viewport);

    Check("Vue : conversion pixel vers monde X",
          Near(world.x, -56.0f));
    Check("Vue : conversion pixel vers monde Y",
          Near(world.y, 36.0f));
    Check("Vue : aller-retour pixel X",
          Near(pixelBack.x, pixel.x));
    Check("Vue : aller-retour pixel Y",
          Near(pixelBack.y, pixel.y));

    view.Reset();
    view.PanByPixels(100.0f, -50.0f);

    Check("Vue : deplacement horizontal",
          Near(view.center.x, -100.0f));
    Check("Vue : deplacement vertical",
          Near(view.center.y, 50.0f));

    view.Reset();
    view.zoom = 2.0f;

    const NkVec2f anchorPixel{600.0f, 250.0f};
    const NkVec2f anchorBefore =
        view.PixelToWorld(anchorPixel, viewport);

    view.ZoomAtPixel(2.0f, anchorPixel, viewport);

    const NkVec2f anchorAfter =
        view.PixelToWorld(anchorPixel, viewport);

    Check("Vue : zoom double",
          Near(view.zoom, 4.0f));
    Check("Vue : ancre X immobile au zoom",
          Near(anchorBefore.x, anchorAfter.x));
    Check("Vue : ancre Y immobile au zoom",
          Near(anchorBefore.y, anchorAfter.y));

    view.zoom = 1.0f;
    view.ZoomAtPixel(0.0001f, anchorPixel, viewport);

    Check("Vue : limite minimale du zoom",
          Near(view.zoom, NkRefView::kZoomMin));

    view.Reset();
    view.ZoomAtPixel(1000.0f, anchorPixel, viewport);

    Check("Vue : limite maximale du zoom",
          Near(view.zoom, NkRefView::kZoomMax));

    view.zoom = 1.0f;
    const float32 grid1 = view.GridSpacing(50.0f);

    view.zoom = 0.5f;
    const float32 grid2 = view.GridSpacing(50.0f);

    Check("Vue : grille adaptee au zoom",
          grid2 > grid1);
          
    // Vérifie la valeur exacte de l'espacement de la grille.
          view.zoom = 1.0f;
          Check("Vue : espacement exact de la grille",
                Near(view.GridSpacing(5.0f), 8.0f));      

    // ============================================================
    // 2. TESTS DE LA PLANCHE
    // ============================================================

    NkRefBoard board;
    NkString emptyPath;

    const uint32 id1 =
        board.AddItem({10.0f, 20.0f}, 100, 80, emptyPath);

    const uint32 id2 =
        board.AddItem({10.0f, 20.0f}, 200, 120, emptyPath);

    Check("Planche : premier identifiant",
          id1 == 1);
    Check("Planche : deuxieme identifiant distinct",
          id2 == 2);
    Check("Planche : nombre de deux images",
          board.items.Size() == 2);
    Check("Planche : position initiale",
          Near(board.items[0].pos.x, 10.0f) &&
          Near(board.items[0].pos.y, 20.0f));
    Check("Planche : dimensions de la premiere image",
          board.items[0].texW == 100 &&
          board.items[0].texH == 80);

    NkVec2f half = NkRefBoard::HalfSize(board.items[0]);

    Check("Planche : demi-taille X",
          Near(half.x, 50.0f));
    Check("Planche : demi-taille Y",
          Near(half.y, 40.0f));

    Check("Planche : centre contenu dans image",
          NkRefBoard::Contains(board.items[0], {10.0f, 20.0f}));
    
    // Vérifie que le bord droit de l'image est inclus.
    Check("Planche : bord droit inclus",
          NkRefBoard::Contains(board.items[0], {60.0f, 20.0f}));
          
    Check("Planche : point exterieur rejete",
          !NkRefBoard::Contains(board.items[0], {1000.0f, 1000.0f}));

    Check("Planche : element du dessus detecte",
          board.HitTest({10.0f, 20.0f}) == 1);

    board.Select(0, false);

    Check("Planche : selection simple",
          board.items[0].selected &&
          !board.items[1].selected &&
          board.active == 0);

    board.Select(1, true);

    Check("Planche : selection additive",
          board.items[0].selected &&
          board.items[1].selected);

    board.MoveSelected({5.0f, -3.0f});

    Check("Planche : deplacement des elements selectionnes",
          Near(board.items[0].pos.x, 15.0f) &&
          Near(board.items[0].pos.y, 17.0f) &&
          Near(board.items[1].pos.x, 15.0f));

    board.MirrorSelected(true);

    Check("Planche : miroir horizontal",
          board.items[0].mirrorX &&
          board.items[1].mirrorX);

    board.MirrorSelected(false);

    Check("Planche : miroir vertical",
          board.items[0].mirrorY &&
          board.items[1].mirrorY);

    board.ClearSelection();
    board.Select(0, false);

    const int32 swapped = board.RaiseActive(true);

    Check("Planche : changement de profondeur",
          swapped == 1 &&
          board.active == 1 &&
          board.items[1].id == id1);

    board.ClearSelection();
    board.Select(0, false);
    board.Select(1, true);

    NkVector<int32> removed;
    board.RemoveSelected(removed);

    Check("Planche : suppression des elements selectionnes",
          board.items.Empty() &&
          removed.Size() == 2);

    board.BeginStroke(10, 20, 30, 2.5f, {1.0f, 2.0f});

    Check("Planche : creation d'un trait",
          board.strokes.Size() == 1 &&
          board.strokes[0].points.Size() == 1);

    board.AppendStrokePoint({1.1f, 2.1f}, 1.0f);

    Check("Planche : filtrage des micro mouvements",
          board.strokes[0].points.Size() == 1);

    board.AppendStrokePoint({5.0f, 6.0f}, 1.0f);

    Check("Planche : ajout d'un point au trait",
          board.strokes[0].points.Size() == 2);

    board.UndoStroke();

    Check("Planche : annulation du dernier trait",
          board.strokes.Empty());

    // ============================================================
    // 3. TESTS DU FORMAT DE FICHIER
    // ============================================================

    NkRefBoard fileBoard;

    fileBoard.AddItem({12.5f, -7.0f}, 64, 32, emptyPath);
    fileBoard.AddItem({100.0f, 200.0f}, 128, 96, emptyPath);

    fileBoard.items[0].scale = 1.5f;
    fileBoard.items[0].rotationDeg = 25.0f;
    fileBoard.items[0].opacity = 0.75f;
    fileBoard.items[0].mirrorX = true;

    fileBoard.items[1].scale = 0.8f;
    fileBoard.items[1].mirrorY = true;

    fileBoard.BeginStroke(20, 40, 60, 3.0f, {2.0f, 4.0f});
    fileBoard.AppendStrokePoint({8.0f, 9.0f}, 0.1f);

    const uint8 image1[] = {1, 2, 3, 4, 5};
    const uint8 image2[] = {10, 20, 30};

    NkRefFileImage images[2];
    images[0].data = image1;
    images[0].size = sizeof(image1);
    images[1].data = image2;
    images[1].size = sizeof(image2);

    NkRefView savedView;
    savedView.center = {15.0f, -25.0f};
    savedView.zoom = 2.5f;

    NkVector<uint8> bytes1;
    NkVector<uint8> bytes2;

    NkRefSerialize(bytes1, fileBoard, images, savedView, true, false);

    Check("Fichier : donnees serialisees non vides",
          !bytes1.Empty());

    Check("Fichier : signature NKRF",
          bytes1.Size() >= 8 &&
          bytes1[0] == 'N' &&
          bytes1[1] == 'K' &&
          bytes1[2] == 'R' &&
          bytes1[3] == 'F');

    Check("Fichier : version 1",
          bytes1.Size() >= 8 &&
          bytes1[4] == 1 &&
          bytes1[5] == 0 &&
          bytes1[6] == 0 &&
          bytes1[7] == 0);

    NkRefSerialize(bytes2, fileBoard, images, savedView, true, false);

    bool sameBytes = bytes1.Size() == bytes2.Size();

    if (sameBytes) {
        for (usize i = 0; i < bytes1.Size(); ++i) {
            if (bytes1[i] != bytes2[i]) {
                sameBytes = false;
                break;
            }
        }
    }

    Check("Fichier : serialisation deterministe",
          sameBytes);

    NkVector<NkRefLoadedItem> loadedItems;
    NkVector<NkRefStroke> loadedStrokes;
    NkRefView loadedView;
    bool loadedDark = false;
    bool loadedGrid = true;

    const bool loaded = NkRefDeserialize(
        bytes1.Data(), bytes1.Size(),
        loadedItems, loadedStrokes,
        loadedView, loadedDark, loadedGrid);

    Check("Fichier : lecture reussie",
          loaded);

    Check("Fichier : nombre d'images restaure",
          loadedItems.Size() == 2);

    Check("Fichier : position restauree",
          Near(loadedItems[0].item.pos.x, 12.5f) &&
          Near(loadedItems[0].item.pos.y, -7.0f));

    Check("Fichier : echelle restauree",
          Near(loadedItems[0].item.scale, 1.5f));

    Check("Fichier : rotation restauree",
          Near(loadedItems[0].item.rotationDeg, 25.0f));

    Check("Fichier : opacite restauree",
          Near(loadedItems[0].item.opacity, 0.75f));

    Check("Fichier : miroir X restaure",
          loadedItems[0].item.mirrorX);

    Check("Fichier : miroir Y restaure",
          loadedItems[1].item.mirrorY);

    Check("Fichier : octets source de la premiere image",
          loadedItems[0].src.Size() == sizeof(image1) &&
          loadedItems[0].src[0] == 1 &&
          loadedItems[0].src[4] == 5);

    Check("Fichier : octets source de la deuxieme image",
          loadedItems[1].src.Size() == sizeof(image2) &&
          loadedItems[1].src[0] == 10 &&
          loadedItems[1].src[2] == 30);

    Check("Fichier : centre de vue restaure",
          Near(loadedView.center.x, 15.0f) &&
          Near(loadedView.center.y, -25.0f));

    Check("Fichier : zoom restaure",
          Near(loadedView.zoom, 2.5f));

    Check("Fichier : theme sombre restaure",
          loadedDark);

    Check("Fichier : grille masquee restauree",
          !loadedGrid);

    Check("Fichier : trait restaure",
          loadedStrokes.Size() == 1 &&
          loadedStrokes[0].points.Size() == 2);

    Check("Fichier : couleur du trait restauree",
          loadedStrokes[0].r == 20 &&
          loadedStrokes[0].g == 40 &&
          loadedStrokes[0].b == 60);

    // Une signature invalide doit être refusée.
    NkVector<uint8> badBytes;

    for (usize i = 0; i < bytes1.Size(); ++i)
        badBytes.PushBack(bytes1[i]);

    badBytes[0] = 'X';

    NkVector<NkRefLoadedItem> badItems;
    NkVector<NkRefStroke> badStrokes;
    NkRefView badView;
    bool badDark = false;
    bool badGrid = true;

    Check("Fichier : signature invalide rejetee",
          !NkRefDeserialize(
              badBytes.Data(), badBytes.Size(),
              badItems, badStrokes,
              badView, badDark, badGrid));

    Check("Fichier : donnees tronquees rejetees",
          !NkRefDeserialize(
              bytes1.Data(), bytes1.Size() - 1,
              badItems, badStrokes,
              badView, badDark, badGrid));

    // ============================================================
    // BILAN
    // ============================================================

    std::printf("\nTests executes : %d\n", total);
    std::printf("Echecs : %d\n", failures);

    if (failures == 0)
        std::printf("TOUS LES TESTS PASSENT\n");
    else
        std::printf("DES TESTS ONT ECHOUE\n");

    return failures == 0 ? 0 : 1;
}