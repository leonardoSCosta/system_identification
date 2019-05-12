#ifndef PRBSGENERATOR_H
#define PRBSGENERATOR_H

#include <qmath.h>
#include <QDebug>
class PRBSGenerator
{
    quint8 buffer;
    quint8 initialValue;
    int count;
public:
    PRBSGenerator();

    void startPRBS();
    double dGetValue(double Amplitude);
    int getCount() const;
};

#endif // PRBSGENERATOR_H
