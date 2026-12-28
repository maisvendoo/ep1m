#ifndef MSUD_DISPLAY_H
#define MSUD_DISPLAY_H

#include    "display.h"

#include    "status-bar.h"
//#include    "manometer-arrow.h"
#include    "manometer.h"


class MsudDisplay : public AbstractDisplay
{
public:
    MsudDisplay(QWidget *parent = Q_NULLPTR,
                Qt::WindowFlags f = Qt::WindowFlags());

    ~MsudDisplay() override;

    void init() override;

    void update(double t, double dt) override;

private:
    QString familyFont_;

    QLabel* fon_;

    QLabel* labMode_;
    QLabel* labKO_TC_;
    QLabel* labKO_DB_;
    QLabel* labKO_MK_;
    QLabel* labKO_DM_;
    QLabel* labKO_NC_;
    QLabel* labKO_OB_;
    QLabel* labKO_KZ_;
    QLabel* labKO_OV_;
    QLabel* labKO_MPK_;
    QLabel* labPC1_;
    QLabel* labPC2_;
    QLabel* labPC3_;

    StatusBar* sbTyaga_;
    StatusBar* sbCurrent_;
    QLabel* labTyaga_;
    QLabel* labCurrent_;

    QLabel* labV1_;
    QLabel* labV2_;
    QLabel* labI1_;
    QLabel* labI2_;


    QLabel* labFieldWeak1_;
    QLabel* labFieldWeak2_;
    QLabel* labFieldWeak3_;

    StatusBar* sbCurrentEPT_;
    StatusBar* sbVoltageEPT_;
    QLabel* labCurrentEPT_;
    QLabel* labVoltageEPT_;

    Manometer* man11_;
    Manometer* man12_;
    Manometer* man21_;
    Manometer* man22_;


    QLabel* labCurTime_;

    double timerBlink_ = 0.0;
    double timeoutBlink_ = 0.5;  ///< полупериод для таймера

    double upd_interval = 0.1;
    double upd_time = 0.0;
    int  upd_block = 0;

    void initDisplay_();

    // Создание и расположение лейбла
    void createLab_(QLabel*& lab, QSize size,
                    QString color,
                    Qt::Alignment align = Qt::AlignHCenter);

    // Отображение лейбла/скрытие/стар "моргания"
    void setStateLabKO_(QLabel*& lab, int signalEnum, bool blink_visible);
};

#endif // MSUD_DISPLAY_H
