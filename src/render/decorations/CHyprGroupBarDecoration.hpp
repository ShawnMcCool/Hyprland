#pragma once

#include "IHyprWindowDecoration.hpp"
#include "../../devices/IPointer.hpp"
#include <vector>
#include "../Texture.hpp"
#include <string>
#include "../../helpers/memory/Memory.hpp"

void refreshGroupBarGradients();

class CHyprGroupBarDecoration : public IHyprWindowDecoration {
  public:
    CHyprGroupBarDecoration(PHLWINDOW);
    virtual ~CHyprGroupBarDecoration() = default;

    virtual SDecorationPositioningInfo getPositioningInfo() override;

    virtual void                       onPositioningReply(const SDecorationPositioningReply& reply) override;

    virtual void                       draw(Render::CRenderContext& ctx, PHLMONITOR, float const& a, const Render::SWindowRenderPresentation& presentation) override;

    virtual eDecorationType            getDecorationType() override;

    virtual void                       updateWindow(PHLWINDOW) override;

    virtual void                       damageEntire() override;

    virtual bool                       onInputOnDeco(const eInputType, const Vector2D&, std::any = {}) override;

    virtual eDecorationLayer           getDecorationLayer() override;

    virtual uint64_t                   getDecorationFlags() override;

    virtual std::string                getDisplayName() override;

  private:
    CBox                      m_assignedBox = {0};

    PHLWINDOWREF              m_window;

    std::vector<PHLWINDOWREF> m_dwGroupMembers;

    float                     m_barWidth;
    float                     m_barHeight;

    std::optional<bool>       m_bLastVisibilityStatus;

    // the titles of the last draw. Bars of one group share them.
    std::vector<SP<Render::ITexture>> m_titleTextures;

    CBox                              assignedBoxGlobal();
    CBox                              assignedBoxGlobal(const Render::SWindowRenderPresentation& presentation);
    bool                              visible();

    bool                              onBeginWindowDragOnDeco(const Vector2D&);
    bool                              onEndWindowDragOnDeco(const Vector2D&, PHLWINDOW);
    bool                              onMouseButtonOnDeco(const Vector2D&, const IPointer::SButtonEvent&);
    bool                              onScrollOnDeco(const Vector2D&, const IPointer::SAxisEvent);
};
