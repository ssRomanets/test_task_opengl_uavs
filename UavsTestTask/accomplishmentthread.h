#ifndef ACCOMPLISHMENTTHREAD_H
#define ACCOMPLISHMENTTHREAD_H

#include <QThread>
#include <QList>
#include "uavsData.h"

//поток распаковки и обработки сырых данных из любого файла hgt
//и в этом же потоке происходит расчет искомой области радиовидимости
class accomplishmentThread : public QThread
{
    Q_OBJECT

public:
    accomplishmentThread(QObject* parent = nullptr);
    ~accomplishmentThread();

    //осуществление запуска используемого потока
    void run();

public:
    //словарь загружаемых данных (короткое имя файла и обработанные данные по байтам в нем в соответствии со структурой st_uavsInfoData)
    std::map<std::string, st_uavsInfoData> m_uavsInfoDataMap;

    //список массивов байт загруженных hgt- файлов
    QList<QByteArray>        m_dataUavsHgtList;
    //вектор-список коротких имен загруженных hgt- файлов
    std::vector<std::string> m_fileNameUavsHgtVector;
    //флаг обработки данных по каждому загруженному hgt-файлу (когда он отключен идет расчет искомой области радиовидимости
    //по данным hgt файла с коротким именем m_uavsHgtName)
    bool m_samplingInputData {false};

    //короткое имя некоторого выбранного загруженного файла hgt, по данным которого будем решать поставленную задачу
    //этого тестового задания
    std::string m_uavsHgtName;

signals:
    //сигнал о том, что данные по всем байтам загруженного списка hgt файлов обработаны и
    //сформипован короткий вектор-список коротких имен загруженных hgt-файлов uavsHgtNamesVector
    void signalFinalSamplingInputDataThread (const std::vector<std::string>& uavsHgtNamesVector);
    //сигнал о том что рассчет по поставленной задаче выполнен и начинается визуализация искомого результата
    //в Q3DSurface
    void signalDefinedUavsAreaVisibility();

    //индикация обработки данных по каждому файлу
    //progressPos - номер обработанного hgt файла, progressMax - номер последнего загруженного файла
    void sendProgressData(int progressPos, int progressMax);
};

#endif // ACCOMPLISHMENTTHREAD_H
