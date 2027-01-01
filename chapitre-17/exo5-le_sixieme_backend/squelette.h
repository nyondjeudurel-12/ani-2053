#pragma once

// Interface commune que tous les backends 2D doivent respecter.
#include "NKCanvas/Renderer/Core/NkIRenderer2D.h"

namespace nkentseu {
namespace renderer {

// Squelette de vérification d'un futur backend Metal.
class NkMetalRenderer2DSkeleton final : public NkIRenderer2D {
public:
    // Initialisation et cycle de vie.
    bool Initialize(NkIGraphicsContext *ctx) override {
        (void)ctx;
        return false;
    }

    void Shutdown() override {
        // Arrêt du backend.
    }

    bool IsValid() const override {
        return false;
    }

    // Gestion des frames.
    bool Begin() override {
        return false;
    }

    void End() override {
        // Fin de frame.
    }

    bool IsInFrame() const override {
        return false;
    }

    void Flush() override {
        // Envoi des commandes de rendu.
    }

    // Effacement.
    void Clear(const NkColor2D &color) override {
        (void)color;
    }

    // Caméra et vue.
    void SetView(const NkView2D &view) override {
        (void)view;
    }

    NkView2D GetView() const override {
        return {};
    }

    NkView2D GetDefaultView() const override {
        return {};
    }

    // Viewport.
    void SetViewport(const NkRect2i &viewport) override {
        (void)viewport;
    }

    NkRect2i GetViewport() const override {
        return {};
    }

    // Mélange des couleurs.
    void SetBlendMode(NkBlendMode mode) override {
        (void)mode;
    }

    NkBlendMode GetBlendMode() const override {
        return {};
    }

    // Dessin des sprites et du texte.
    void Draw(const NkSprite &sprite) override {
        (void)sprite;
    }

    void Draw(const NkText &text) override {
        (void)text;
    }

    // Primitives géométriques.
    void DrawPoint(NkVec2f pos, const NkColor2D &color, float32 size) override {
        (void)pos;
        (void)color;
        (void)size;
    }

    void DrawLine(NkVec2f a, NkVec2f b, const NkColor2D &color,
                  float32 thickness) override {
        (void)a;
        (void)b;
        (void)color;
        (void)thickness;
    }

    void DrawRect(NkRect2f rect, const NkColor2D &color, float32 outline,
                  const NkColor2D &outlineColor) override {
        (void)rect;
        (void)color;
        (void)outline;
        (void)outlineColor;
    }

    void DrawFilledRect(NkRect2f rect, const NkColor2D &color) override {
        (void)rect;
        (void)color;
    }

    void DrawCircle(NkVec2f center, float32 radius, const NkColor2D &color,
                    uint32 segments, float32 outline,
                    const NkColor2D &outlineColor) override {
        (void)center;
        (void)radius;
        (void)color;
        (void)segments;
        (void)outline;
        (void)outlineColor;
    }

    void DrawFilledCircle(NkVec2f center, float32 radius,
                          const NkColor2D &color, uint32 segments) override {
        (void)center;
        (void)radius;
        (void)color;
        (void)segments;
    }

    void DrawTriangle(NkVec2f a, NkVec2f b, NkVec2f c,
                      const NkColor2D &color, float32 outline,
                      const NkColor2D &outlineColor) override {
        (void)a;
        (void)b;
        (void)c;
        (void)color;
        (void)outline;
        (void)outlineColor;
    }

    void DrawFilledTriangle(NkVec2f a, NkVec2f b, NkVec2f c,
                            const NkColor2D &color) override {
        (void)a;
        (void)b;
        (void)c;
        (void)color;
    }

    // Géométrie personnalisée.
    void DrawVertices(const NkVertex2D *vertices, uint32 vertexCount,
                      const uint32 *indices, uint32 indexCount,
                      const NkTexture *texture) override {
        (void)vertices;
        (void)vertexCount;
        (void)indices;
        (void)indexCount;
        (void)texture;
    }

    // Statistiques.
    NkRenderStats2D GetStats() const override {
        return {};
    }

    void ResetStats() override {
        // Réinitialisation des statistiques.
    }

    // Conversion des coordonnées.
    NkVec2f MapPixelToCoords(NkVec2i pixel) const override {
        (void)pixel;
        return {};
    }

    NkVec2i MapCoordsToPixel(NkVec2f point) const override {
        (void)point;
        return {};
    }
};

} // namespace renderer
} // namespace nkentseu