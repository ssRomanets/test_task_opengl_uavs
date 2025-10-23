#include "accomplishment.h"

#include "uavsData.h"
#include "iostream"

Accomplishment::Accomplishment(QObject *parent): QObject(parent)
{
    m_thread = new accomplishmentThread();
    connect(m_thread, &accomplishmentThread::signalFinalSamplingInputDataThread, this, &Accomplishment::slotFinalSamplingInputDataThread);
    connect(m_thread, &accomplishmentThread::signalDefinedUavsAreaVisibility, this, &Accomplishment::slotDefinedUavsAreaVisibility);
}

Accomplishment::~Accomplishment()
{
    //в конце программы останавливаем поток, если он запущен
    if (m_thread->isRunning())  accomplishmentThreadTerminate();

    //в конце программы очищаем все начальные данные по всем загруженным hgt файлам
    //(список массивов байт загруженных hgt- файлов и вектор-список коротких имен загруженных hgt- файлов)
    m_thread->m_dataUavsHgtList.clear();
    m_thread->m_fileNameUavsHgtVector.clear();
}

//запускаем процесса получения и обработки данных по новому списку загруженных файлов
void Accomplishment::createUavsHgtData(const QStringList& filesUavsNamesHgtList) {
    //список массивов байт по ранее загруженным hgt- файлам очищаем
    m_thread->m_dataUavsHgtList.clear();
    //вектор список коротких имен ранее загруженных hgt- файлов
    m_thread->m_fileNameUavsHgtVector.clear();

    if ( filesUavsNamesHgtList.size() > 0)
    {
        for (int count = 0; count < filesUavsNamesHgtList.size(); count++)
        {
            const std::string fullFileNameUavsHgt = filesUavsNamesHgtList.at(count).toStdString();
            const std::string fileNameUavsHgt     = (QString::fromStdString(fullFileNameUavsHgt)).split("/").at((QString::fromStdString(fullFileNameUavsHgt)).split("/").size()-1).toStdString();

            QFile fileUavsHgt(fullFileNameUavsHgt.c_str());
            if (fileUavsHgt.open(QIODevice::ReadOnly))
            {
                m_thread->m_dataUavsHgtList.push_back(fileUavsHgt.readAll());
                m_thread->m_fileNameUavsHgtVector.push_back(fileNameUavsHgt);
            }
        }
        //поток обработки данных и получения результата останавливаем
        if (m_thread->isRunning())  accomplishmentThreadTerminate();

        //активируем флаг обработки новых данных
        m_thread->m_samplingInputData = true;

        //запускаем поток обработки данных и получения результата
        m_thread->start();
    }
}

//начинается ключевой этап решения поставленной задачи
void Accomplishment::definingUavsAreaVisibility(const std::string& uavsHgtName)
{
    m_thread->m_uavsHgtName           = uavsHgtName;
    //активируем функцию run в уже запущенном потоке
    if (!m_thread->isRunning())  m_thread->start();
}

//задаем начальную точку территории нахождения области радиовидимости по широте
void Accomplishment::inUavsRectLat(const std::string& uavsHgtName)
{
    if (m_thread->m_uavsInfoDataMap[uavsHgtName].antennaPointLatLon.first - m_thread->m_uavsInfoDataMap[uavsHgtName].radVisibleUavsLat <= 0)
    {
        m_thread->m_uavsInfoDataMap[uavsHgtName].inUavsRectLat = 0;
    }
    else
    {
        m_thread->m_uavsInfoDataMap[uavsHgtName].inUavsRectLat =
        m_thread->m_uavsInfoDataMap[uavsHgtName].antennaPointLatLon.first -  m_thread->m_uavsInfoDataMap[uavsHgtName].radVisibleUavsLat;
    }
}

//задаем начальную точку территории нахождения области радиовидимости по долготе
void Accomplishment::inUavsRectLon(const std::string& uavsHgtName)
{
    if ( m_thread->m_uavsInfoDataMap[uavsHgtName].antennaPointLatLon.second -  m_thread->m_uavsInfoDataMap[uavsHgtName].radVisibleUavsLon <= 0)
    {
        m_thread->m_uavsInfoDataMap[uavsHgtName].inUavsRectLon = 0;
    }
    else
    {
        m_thread->m_uavsInfoDataMap[uavsHgtName].inUavsRectLon =
        m_thread->m_uavsInfoDataMap[uavsHgtName].antennaPointLatLon.second -  m_thread->m_uavsInfoDataMap[uavsHgtName].radVisibleUavsLon;
    }
}

//задаем конечную точку территории нахождения области радиовидимости по широте
void Accomplishment::fnUavsRectLat(const std::string& uavsHgtName)
{
    if (
        m_thread->m_uavsInfoDataMap[uavsHgtName].antennaPointLatLon.first + m_thread->m_uavsInfoDataMap[uavsHgtName].radVisibleUavsLat >=
        m_thread->m_uavsInfoDataMap[uavsHgtName].spaceDimLat-1
    )
    {
        m_thread->m_uavsInfoDataMap[uavsHgtName].fnUavsRectLat = m_thread->m_uavsInfoDataMap[uavsHgtName].spaceDimLat-1;
    }
    else
    {
        m_thread->m_uavsInfoDataMap[uavsHgtName].fnUavsRectLat =
        m_thread->m_uavsInfoDataMap[uavsHgtName].antennaPointLatLon.first + m_thread->m_uavsInfoDataMap[uavsHgtName].radVisibleUavsLat;
    }
}

//задаем конечную точку территории нахождения области радиовидимости долготе
void Accomplishment::fnUavsRectLon(const std::string& uavsHgtName)
{
    if (
        m_thread->m_uavsInfoDataMap[uavsHgtName].antennaPointLatLon.second + m_thread->m_uavsInfoDataMap[uavsHgtName].radVisibleUavsLon >=
        m_thread->m_uavsInfoDataMap[uavsHgtName].spaceDimLon-1
    )
    {
        m_thread->m_uavsInfoDataMap[uavsHgtName].fnUavsRectLon = m_thread->m_uavsInfoDataMap[uavsHgtName].spaceDimLon-1;
    }
    else
    {
        m_thread->m_uavsInfoDataMap[uavsHgtName].fnUavsRectLon =
        m_thread->m_uavsInfoDataMap[uavsHgtName].antennaPointLatLon.second + m_thread->m_uavsInfoDataMap[uavsHgtName].radVisibleUavsLon;
    }
}

//определяем абсолютную высоту нахождения беспилотника в точке расположения его антены
void Accomplishment::maxUavsAbsHRect(const std::string& uavsHgtName)
{
    if (
        m_thread->m_uavsInfoDataMap[uavsHgtName].vectorIntHeightData[
            m_thread->m_uavsInfoDataMap[uavsHgtName].antennaPointLatLon.second*m_thread->m_uavsInfoDataMap[uavsHgtName].spaceDimLat +
            m_thread->m_uavsInfoDataMap[uavsHgtName].antennaPointLatLon.first
        ]  >= 0
    )
    {
        m_thread->m_uavsInfoDataMap[uavsHgtName].maxUavsAbsHRect = m_thread->m_uavsInfoDataMap[uavsHgtName].vectorIntHeightData[
            m_thread->m_uavsInfoDataMap[uavsHgtName].antennaPointLatLon.second*m_thread->m_uavsInfoDataMap[uavsHgtName].spaceDimLat +
            m_thread->m_uavsInfoDataMap[uavsHgtName].antennaPointLatLon.first
        ] + m_thread->m_uavsInfoDataMap[uavsHgtName].uavsAntennaHeight;
    }
    else
    {
        m_thread->m_uavsInfoDataMap[uavsHgtName].maxUavsAbsHRect = m_thread->m_uavsInfoDataMap[uavsHgtName].uavsAntennaHeight;
    }
}

//выключаем поток m_thread
void Accomplishment::accomplishmentThreadTerminate()
{
    //флаг обработки данных выключаем
    if (m_thread->m_samplingInputData == true) m_thread->m_samplingInputData = false;
    m_thread->terminate();
    m_thread->wait();
    m_thread->exit();
}

// вектор-список коротких имен всех загруженных hgt файлов передаем в класс MainWindow через класс structUavsWidget
void Accomplishment::slotFinalSamplingInputDataThread(const std::vector<std::string>& uavsHgtNamesVector)
{
    //поток обработки данных и расчета результата поставленной задачи (m_thread) выключается
    accomplishmentThreadTerminate();
    //в класс structUavsWidget отправляем вектор-список uavsHgtNamesVector
    emit signalFinalSamplingInputDataThread(uavsHgtNamesVector);
}

//искомая область радиовидимости определена, осуществляется переход к ее трехмерной визуализации в Q3DSurface
void Accomplishment::slotDefinedUavsAreaVisibility()
{
    //переходим к визуализации трехмерной структуры полученной области радиовидимости с беспилотника
    emit signalDefinedUavsAreaVisibility();
}
