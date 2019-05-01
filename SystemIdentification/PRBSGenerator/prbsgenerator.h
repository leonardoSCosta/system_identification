#ifndef PRBSGENERATOR_H
#define PRBSGENERATOR_H

#include <qmath.h>
#include <QDebug>
class PRBSGenerator
{
    double amplitude;
    quint8 buffer;
    quint8 initialValue;
    int count;
public:
    PRBSGenerator();

    double getAmplitude() const;
    void setAmplitude(double value);

    void startPRBS();
    double dGetValue();
    int getCount() const;
};

#endif // PRBSGENERATOR_H
