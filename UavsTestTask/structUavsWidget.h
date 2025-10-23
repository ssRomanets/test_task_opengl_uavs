#ifndef STRUCTUAVSWIDGET_H
#define STRUCTUAVSWIDGET_H

#include <QVBoxLayout>
#include <QScreen>
#include <QWidget>
#include <QLabel>
#include <QSlider>

#include "accomplishment.h"
#include "structUavsGlWidget.h"

class structUavsGlWidget;

//пользовательский интерфейс для представления результата и определения всех
//необходимых данных для его получения
class structUavsWidget : public QWidget
{
    Q_OBJECT
    
public:
    structUavsWidget(QWidget* parent = nullptr);
    ~structUavsWidget();

    //функция определения всей информации о скаченных hgt файлах
    void setupUavsHgtInfo(const QStringList& filesUavsHgtNames);

    //функция фиксации короткого имени выбранного hgt файла
    void setUavsName(std::string uavsName);

    //функция управления слайдерами, по которым определяются начальные данные
    void fillSlider(QPointer<QSlider> slider, int min, int max, int value);

public slots:
    //слот получения окончательного на последний момент списка имеющихся для работы hgt-файлов
    void slotFinalSamplingInputDataThread(const std::vector<std::string>& uavsHgtNamesVector);
    //слот говорящий о том что визуализация искомого разультата начинается
    void slotDefinedUavsAreaVisibility();

    //слот говорящий о том, что территория на которой будет рещаться поставленная задача определена
    void slotFixAreaUavsVisibility();

    //слот удаления всей информации о пока имеющимся hgt файле с коротким именем uavsHgtName
    //из словаря m_accomplishment->m_thread->m_uavsInfoDataMap
    void slotEraseUavsInfoDataMap(const std::string& uavsHgtName);

    //слот задания радиуса максимальной радиовидимости по широте из точки расположения антены беспилотника
    void setRadVisibleUavsLat(int value);
    //слот задания радиуса максимальной радиовидимости по долготе из точки расположения антены беспилотника
    void setRadVisibleUavsLon(int value);
    //слот задания широты расположения антены беспилотника
    void setAntennaPointLat(int value);
    //слот задания долготы точки расположения антены беспилотника
    void setAntennaPointLon(int value);
    //слот задания высоты антены беспилотника относительно уровня моря или поверхности земли
    void setUavsAntennaHeight(int value);

signals:
    //сигнал передачи списка всех имеющихся из рассмотрения hgt файлов из класса structUavsWidget в класс MainWindow
    void signalSetupUavsHgtCurrentName(const std::vector<std::string>& uavsNamesVector);

public:
    //указатель на класс получения, обработки данных и расчета искомого результата
    QPointer<Accomplishment> m_accomplishment {new Accomplishment()};

private:
    //функция активации контролов задания начальных параметров и представления графичечкого трехмерного результата
    void controlsVisible(bool visible);

private:
    //флаг изменения короткого имени рассматриваемого hgt вайла
    //(если оно меняется то данные по контролам входных параметров тоже меняются, при этом никаких событий с них не осуществляется)
    bool m_changeUavsHgtName {false};
    //короткое имя рассматриваемого hgt файла
    std::string m_uavsHgtName {""};

//  контрол предоставления графического тремерного интерфейса в opengl
    QPointer<structUavsGlWidget> m_structUavsGlWidget;

    QPointer<QHBoxLayout>  m_lowLayout1;

    //контролы по заданию радиуса обзора с точки антены беспилотника по широте (надпись и слайдер)
    QPointer<QLabel>      m_radVisibleUavsLatLabel;
    QPointer<QSlider>     m_radVisibleUavsLatSlider;

    //контролы по заданию радиуса обзора с точки антены беспилотника по долготе (надпись и слайдер)
    QPointer<QLabel>      m_radVisibleUavsLonLabel;
    QPointer<QSlider>     m_radVisibleUavsLonSlider;

    QPointer<QHBoxLayout>  m_lowLayout2;

    //контролы по заданию координаты точки расположения антены беспилотника по широте (надпись и слайдер)
    QPointer<QLabel>      m_antennaPointLatLabel;
    QPointer<QSlider>     m_antennaPointLatSlider;

    //контролы по заданию координаты точки расположения антены беспилотника по долготе (надпись и слайдер)
    QPointer<QLabel>      m_antennaPointLonLabel;
    QPointer<QSlider>     m_antennaPointLonSlider;

    //контролы по заданию высоты антены беспилотника либо оносительно земли или относительно уровня моря
    QPointer<QLabel>      m_uavsAntennaHeightLabel;
    QPointer<QSlider>     m_uavsAntennaHeightSlider;

    //размеры делений в километрах по широте и долготе
    double m_deltaLat{0.0};
    double m_deltaLon{0.0};
};

#endif // STRUCTUAVSWIDGET_H
