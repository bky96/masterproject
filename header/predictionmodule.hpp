#ifndef PREDICTIONMODULE_HPP
#define PREDICTIONMODULE_HPP

#include <iostream>
#include <QObject>

class PredictionModule : public QObject {
Q_OBJECT
private:

public:
    PredictionModule(QObject *parent = nullptr);
    ~PredictionModule();

signals:

public slots:

};

#endif //PREDICTIONMODULE_HPP