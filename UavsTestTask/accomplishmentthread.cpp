#include "accomplishmentThread.h"
#include "transformation.h"

#include <iostream>

accomplishmentThread::accomplishmentThread(QObject* parent){}

accomplishmentThread::~accomplishmentThread(){}

//запускаем используемый поток
void accomplishmentThread::run()
{
    if (m_samplingInputData)
    {
        //обрабатываем новые загруженные данные если они появились
        std::vector<std::string> uavsHgtNamesVector;
        uavsHgtNamesVector.resize(0);

        //формируем список коротких имен уже имеющехся загруженных файлов
        if (m_uavsInfoDataMap.size() != 0) for (auto mapIter = m_uavsInfoDataMap.begin(); mapIter != m_uavsInfoDataMap.end(); mapIter++)   uavsHgtNamesVector.push_back(mapIter->first);

        for (int count = 0; count <= m_dataUavsHgtList.size()-1; count++)
        {
            bool fileUavsHgtExist = false;
            if (uavsHgtNamesVector.size() != 0)
            {
                std::vector<std::string>::iterator vectorStrIt = std::find(uavsHgtNamesVector.begin(), uavsHgtNamesVector.end(), m_fileNameUavsHgtVector[count]);
                if (vectorStrIt == uavsHgtNamesVector.end()) fileUavsHgtExist = false; else fileUavsHgtExist = true;
            }

            //если короткого имени загруженного hgt файла нет в ключах словаря m_uavsInfoDataMap, то проводим соотвествующую обработку
            //байтов этого файла
            if (!fileUavsHgtExist)
            {
                m_uavsInfoDataMap[m_fileNameUavsHgtVector[count]].vectorIntHeightData.resize(m_uavsInfoDataMap[m_fileNameUavsHgtVector[count]].spaceDimLat*m_uavsInfoDataMap[m_fileNameUavsHgtVector[count]].spaceDimLon);

                // calculate the correct file offset
                int value_offset = 2; // 16 bit short integers, 2 bytes

                for (int lat_row = 0; lat_row <= m_uavsInfoDataMap[m_fileNameUavsHgtVector[count]].spaceDimLat-1; lat_row++)
                {
                    for (int lon_col = 0; lon_col <= m_uavsInfoDataMap[m_fileNameUavsHgtVector[count]].spaceDimLon-1; lon_col++)
                    {
                        int file_offset = (lon_col + m_uavsInfoDataMap[m_fileNameUavsHgtVector[count]].spaceDimLon * (m_uavsInfoDataMap[m_fileNameUavsHgtVector[count]].spaceDimLat - 1 - lat_row)) * value_offset;

                        if (
                            ( ((int16_t)(m_dataUavsHgtList.at(count)[file_offset] <<8 | m_dataUavsHgtList.at(count)[file_offset+1]) == minInt16) ) ||
                            ( ((int16_t)(m_dataUavsHgtList.at(count)[file_offset] <<8 | m_dataUavsHgtList.at(count)[file_offset+1]) == maxInt16) )
                        )
                        {
                            //это точки нулевого уровня (они может быть и битые)
                            m_uavsInfoDataMap[m_fileNameUavsHgtVector[count]].vectorIntHeightData[lon_col*m_uavsInfoDataMap[m_fileNameUavsHgtVector[count]].spaceDimLat + lat_row] = 0;
                        }
                        else
                        {
                            m_uavsInfoDataMap[m_fileNameUavsHgtVector[count]].vectorIntHeightData[lon_col*m_uavsInfoDataMap[m_fileNameUavsHgtVector[count]].spaceDimLat + lat_row] =
                            (int16_t)(m_dataUavsHgtList.at(count)[file_offset] <<8 | m_dataUavsHgtList.at(count)[file_offset+1]);
                        }
                    }
                }

                //вычисляем минимальную высоту рельефа по каждому загруженному hgt файлу
                m_uavsInfoDataMap[m_fileNameUavsHgtVector[count]].minIntHeightData =
                *std::min_element(m_uavsInfoDataMap[m_fileNameUavsHgtVector[count]].vectorIntHeightData.begin(),  m_uavsInfoDataMap[m_fileNameUavsHgtVector[count]].vectorIntHeightData.end());

                //определяем косинус угла по широте на основании имени нового загруженного hgt файла
                QString fileNameUavsHgtString   = QString::fromStdString(m_fileNameUavsHgtVector[count]);
                QString fileNameNSUavsHgtString = "";

                if      (fileNameUavsHgtString.split("E").size() > 1) fileNameNSUavsHgtString = fileNameUavsHgtString.split("E").at(0);
                else if (fileNameUavsHgtString.split("W").size() > 1) fileNameNSUavsHgtString = fileNameUavsHgtString.split("W").at(0);

                if      (fileNameNSUavsHgtString.split("N").size() > 1) m_uavsInfoDataMap[m_fileNameUavsHgtVector[count]].cosLat = cos(mathPi*fileNameNSUavsHgtString.split("N").at(1).toDouble()/180.0);
                else if (fileNameNSUavsHgtString.split("S").size() > 1) m_uavsInfoDataMap[m_fileNameUavsHgtVector[count]].cosLat = cos(mathPi*fileNameNSUavsHgtString.split("S").at(1).toDouble()/180.0);

                //формируем список коротких имен всех имеющехся загруженных файлов
                uavsHgtNamesVector.push_back(m_fileNameUavsHgtVector[count]);
            }
            if (m_dataUavsHgtList.size()>1) emit sendProgressData(count, m_dataUavsHgtList.size()-1);
        }
        //сигнализируем о том что обработка всех байтов по всем новым загруженным файлам выполнена
        //и в сигнал окончания обработки отправляем вектор-список коротких имен всех загруженых файлов
        emit signalFinalSamplingInputDataThread(uavsHgtNamesVector);
    }
    else
    {
        //второй пункт желательной части задания
        //(реализация выполнения алгоритма в отдельном потоке для сохранения работоспособности
        //графического интерфейса приложения во время работы алгоритма)
        int uavsRectWidth  = m_uavsInfoDataMap[m_uavsHgtName].fnUavsRectLat - m_uavsInfoDataMap[m_uavsHgtName].inUavsRectLat + 1;
        int uavsRectHeight = m_uavsInfoDataMap[m_uavsHgtName].fnUavsRectLon - m_uavsInfoDataMap[m_uavsHgtName].inUavsRectLon + 1;

        m_uavsInfoDataMap[m_uavsHgtName].vectorMaskUavsRect.resize(uavsRectWidth*uavsRectHeight);

        for (int i = 0; i < uavsRectWidth; i++) for (int j = 0; j < uavsRectHeight; j++) m_uavsInfoDataMap[m_uavsHgtName].vectorMaskUavsRect[uavsRectWidth*j+i] = 0;

        //фиксируем точку расположения антены на беспилотнике
        m_uavsInfoDataMap[m_uavsHgtName].vectorMaskUavsRect[
            uavsRectWidth*(m_uavsInfoDataMap[m_uavsHgtName].antennaPointLatLon.second-m_uavsInfoDataMap[m_uavsHgtName].inUavsRectLon)+
            (m_uavsInfoDataMap[m_uavsHgtName].antennaPointLatLon.first - m_uavsInfoDataMap[m_uavsHgtName].inUavsRectLat)
        ] = 1;

        std::vector<std::pair<int, int>> vectorPoints;
        vectorPoints.resize(0);
        vectorPoints.push_back({m_uavsInfoDataMap[m_uavsHgtName].antennaPointLatLon.first, m_uavsInfoDataMap[m_uavsHgtName].antennaPointLatLon.second});

        //запускаем функцию реализации алгоритма расчета области радиовидимости
        createMaskData(
            m_uavsInfoDataMap[m_uavsHgtName].spaceDimLat,
            m_uavsInfoDataMap[m_uavsHgtName].inUavsRectLat, m_uavsInfoDataMap[m_uavsHgtName].inUavsRectLon,
            m_uavsInfoDataMap[m_uavsHgtName].fnUavsRectLat, m_uavsInfoDataMap[m_uavsHgtName].fnUavsRectLon,
            vectorPoints, m_uavsInfoDataMap[m_uavsHgtName].maxUavsAbsHRect, 1,
            m_uavsInfoDataMap[m_uavsHgtName].vectorIntHeightData, m_uavsInfoDataMap[m_uavsHgtName].vectorMaskUavsRect
        );

        //безопасный выход из потока, при этом поток работает так как пользователь может еще долго пользоваться
        //при определении нужного участка радиовидимости для него
        //при этом определенные данные не портятся и их можно по константой ссылке забрать из другого места
        //и по сигналу где угодно использовать
        emit signalDefinedUavsAreaVisibility();
    }
}
