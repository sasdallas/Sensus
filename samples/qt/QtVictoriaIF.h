/**
 * @file samples\qt\QtVictoriaIF.h
 * @brief Volvo's interface between Qt apps and the HMI
 *
 * There are no public headers for this one. These are hand written declarations of
 * what the sample uses, matching the names in def/QtVictoriaIF.def.
 */

#pragma once

namespace QtVictoriaIF_Common {
    enum QVICIF_WIDGET_STATE { Maximized = 3, Suspend = 7 };
}

// 15 virtual functions. Only the two used here have known names.
class AbstractQVICIFBuiltInSystemUICallBack {
public:
    virtual void reserved0() {}
    virtual void reserved1() {}
    virtual void reserved2() {}
    virtual void reserved3() {}
    virtual void reserved4() {}
    virtual void reserved5() {}
    virtual void notifyWillSetWidgetState() {}
    virtual void notifyDidSetWidgetState() {}
    virtual void reserved8() {}
    virtual void reserved9() {}
    virtual void reserved10() {}
    virtual void reserved11() {}
    virtual void reserved12() {}
    virtual void reserved13() {}
    virtual void reserved14() {}
};

class QVICIFBuiltInSystemUI {
public:
    enum QVICIF_PAUSING_RESULT { NoCapture = 1 };
    enum QVICIF_DRAWING_RESULT { FirstDrawCompleted = 0, NoDraw = 1 };
    static QVICIFBuiltInSystemUI *GetInstance();
    void Initialize();
    bool AddEventCallback(const AbstractQVICIFBuiltInSystemUICallBack *callback);
    bool DeleteEventCallback(const AbstractQVICIFBuiltInSystemUICallBack *callback);
    bool ReportWillSetWidgetStateCompleted(QVICIF_PAUSING_RESULT result) const;
    bool ReportDidSetWidgetStateCompleted(QVICIF_DRAWING_RESULT result) const;
};

class QVICIFUserInterface {
public:
    static QVICIFUserInterface *GetInstance();
    QtVictoriaIF_Common::QVICIF_WIDGET_STATE GetWidgetState() const;
};

class QVICIFQexecIdManager {
public:
    static QVICIFQexecIdManager *GetInstance();
    unsigned int GetQexecId() const;
};
