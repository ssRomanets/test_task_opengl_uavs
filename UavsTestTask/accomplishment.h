#ifndef ACCOMPLISHMENT_H
#define ACCOMPLISHMENT_H

#include <QFile>
#include <QIODevice>
#include <QObject>
#include <QPointer>

#include "accomplishmentThread.h"

//Класс обработки данных и проведения расчетных и подготовительных операций
class Accomplishment : public QObject
{
    Q_OBJECT

public:
    Accomplishment(QObject* parent = nullptr);
    ~Accomplishment();

public:
    //функция запуска процесса получения и обработки данных по новому списку загруженных файлов
    void createUavsHgtData(const QStringList& filesUavsHgtNames);
    //функция запуска решения поставленной задачи
    void definingUavsAreaVisibility(const std::string& uavsHgtName);

    //функция задания начальной точки территории нахождения области радиовидимости по широте
    void inUavsRectLat(const std::string& uavsHgtName);
    //функция задания начальной точки территории нахождения области радиовидимости по долготе
    void inUavsRectLon(const std::string& uavsHgtName);
    //функция задания конечной точки территории нахождения области радиовидимости по широте
    void fnUavsRectLat(const std::string& uavsHgtName);
    //функция задания конечной точки территории нахождения области радиовидимости по долготе
    void fnUavsRectLon(const std::string& uavsHgtName);

    //функция определения абсолютной высоты нахождения беспилотника в точке расположения его антены
    void maxUavsAbsHRect(const std::string& uavsHgtName);

    //указатель на поток в котором проводится и обработка исходных данных и решение самой задачи
    QPointer<accomplishmentThread> m_thread;

public slots:
    //слот получения вектора-списка коротких имен всех загруженных файлов
    void slotFinalSamplingInputDataThread(const std::vector<std::string>& uavsHgtNamesVector);
    //слот говорящий о том что расчет по поставленной задаче выполнен
    void slotDefinedUavsAreaVisibility();

signals:
    //сигнал передачи вектора списка в MainWindow через structUavsWidget
    void signalFinalSamplingInputDataThread(const std::vector<std::string>& uavsHgtNamesVector);
    //сигнал начала проведения искомой визуализации в Q3DSurface
    void signalDefinedUavsAreaVisibility();

private:
    //функция окончания потока
    void accomplishmentThreadTerminate();
};

#endif // ACCOMPLISHMENT_H
