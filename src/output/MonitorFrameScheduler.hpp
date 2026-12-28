#pragma once

#include "Monitor.hpp"
#include "../render/SyncFDManager.hpp"

#include <aquamarine/output/Output.hpp>
#include <chrono>

namespace Monitor {
    class CMonitorFrameScheduler {
      public:
        using stc = std::chrono::steady_clock;

        CMonitorFrameScheduler(PHLMONITOR m);
        ~CMonitorFrameScheduler();

        CMonitorFrameScheduler(const CMonitorFrameScheduler&)            = delete;
        CMonitorFrameScheduler(CMonitorFrameScheduler&&)                 = delete;
        CMonitorFrameScheduler& operator=(const CMonitorFrameScheduler&) = delete;
        CMonitorFrameScheduler& operator=(CMonitorFrameScheduler&&)      = delete;

        void                    onSyncFired();
        void                    onPresented();
        void                    onFrame();
        void                    onWindowCommit(PHLWINDOW window);

        bool                    shouldDefer(Aquamarine::IOutput::scheduleFrameReason reason);
        bool                    hasDeferred() const;
        bool                    followingFullscreen() const;

      private:
        bool                           canRender();
        void                           onFinishRender();
        bool                           newSchedulingEnabled();
        bool                           canFollow(PHLWINDOW window) const;

        bool                           m_renderAtFrame = true;
        bool                           m_pendingThird  = false;
        stc::time_point                m_lastRenderBegun;

        Time::steady_tp                m_lastFollowedCommit;
        SP<EventLoop::CEventLoopTimer> m_deferTimer;

        PHLMONITORREF                  m_monitor;

        UP<Render::ISyncFDManager>     m_sync;

        WP<CMonitorFrameScheduler>     m_self;

        friend class CMonitor;
    };
}
