#include <obs-module.h>
#include <obs-frontend-api.h>
#include <QSystemTrayIcon>
#include <QPainter>
#include <QPixmap>
#include <QTimer>
#include <QPointer>
#include <QIcon>
#include <QApplication>

OBS_DECLARE_MODULE()
MODULE_EXPORT const char *obs_module_description(void) { return "Distinct recording and replay buffer tray indicators"; }
static QPointer<QTimer> timer;
static QPointer<QSystemTrayIcon> tray;
static QIcon original, idle, custom;
static int previous = -1;
static void restore() {
    if (tray && !custom.isNull() && tray->icon().cacheKey() == custom.cacheKey())
        tray->setIcon(original);
    custom = QIcon(); previous = -1;
}
static QIcon make_icon(const QIcon &base, QColor color) {
    QIcon result;
    for (int n : {16, 24, 32, 48, 64}) {
        QPixmap p = base.pixmap(n,n);
        if (p.isNull()) continue;
        p.setDevicePixelRatio(1);
        QPainter painter(&p);
        painter.setRenderHint(QPainter::Antialiasing);
        const qreal w = p.width(), h = p.height(), d = qMin(w,h)*0.43;
        painter.setPen(QPen(QColor("#202020"), qMax(1.0,d*0.13)));
        painter.setBrush(color);
        painter.drawEllipse(QRectF(w-d-0.6,h-d-0.6,d,d));
        painter.end(); result.addPixmap(p);
    }
    return result;
}
static void refresh() {
    auto *current = static_cast<QSystemTrayIcon *>(obs_frontend_get_system_tray());
    if (current != tray.data()) {
        restore(); tray = current; idle = QIcon(); original = QIcon();
    }
    if (!tray) return;
    bool rec = obs_frontend_recording_active();
    bool replay = obs_frontend_replay_buffer_active();
    int state = (rec ? 1 : 0) | (replay ? 2 : 0);
    // Leave OBS streaming and paused-recording indicators untouched.
    if (obs_frontend_streaming_active() || (rec && obs_frontend_recording_paused())) { restore(); return; }
    if (!state) { restore(); idle = tray->icon(); return; }
    if (!custom.isNull() && tray->icon().cacheKey() == custom.cacheKey() && previous == state) return;
    if (custom.isNull() || tray->icon().cacheKey() != custom.cacheKey()) original = tray->icon();
    QIcon base = idle;
    if (base.isNull()) base = QIcon(":/res/images/obs.png");
    if (base.isNull()) base = original;
    const QColor color = state == 1 ? QColor("#ff3030") : state == 2 ? QColor("#3399ff") : QColor("#bf55ff");
    custom = make_icon(base,color);
    if (!custom.isNull()) tray->setIcon(custom);
    previous = state;
}
static void event_cb(enum obs_frontend_event event, void *) {
    if (event == OBS_FRONTEND_EVENT_FINISHED_LOADING && timer) { refresh(); timer->start(); }
    if (event == OBS_FRONTEND_EVENT_EXIT && timer) { timer->stop(); restore(); }
}
bool obs_module_load(void) {
    timer = new QTimer(qApp); timer->setInterval(250);
    QObject::connect(timer.data(), &QTimer::timeout, &refresh);
    obs_frontend_add_event_callback(event_cb,nullptr);
    return true;
}
void obs_module_unload(void) {
    obs_frontend_remove_event_callback(event_cb,nullptr);
    if (timer) { timer->stop(); delete timer.data(); }
    restore();
}
