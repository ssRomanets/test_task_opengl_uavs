#include "structUavsGlWidget.h"
#include "structUavsWidget.h"

#include <iostream>

structUavsWidget::structUavsWidget(QWidget* parent): QWidget(parent)
{
    QPointer<QVBoxLayout> vLayout { new QVBoxLayout()};

    m_radVisibleUavsLatLabel = new QLabel("radius of visibility on Lat direction");
    m_radVisibleUavsLatSlider = new QSlider(Qt::Horizontal);
    m_radVisibleUavsLatSlider->setSingleStep(1);
    m_radVisibleUavsLatSlider->setTickPosition(QSlider::TicksRight);

    m_radVisibleUavsLonLabel = new QLabel("radius of visibility on Lon direction");
    m_radVisibleUavsLonSlider = new QSlider(Qt::Horizontal);
    m_radVisibleUavsLonSlider->setSingleStep(1);
    m_radVisibleUavsLonSlider->setTickPosition(QSlider::TicksRight);

    m_lowLayout1  = new QHBoxLayout;
    m_lowLayout1->addWidget(m_radVisibleUavsLatLabel);
    m_lowLayout1->addWidget(m_radVisibleUavsLatSlider);
    m_lowLayout1->addWidget(m_radVisibleUavsLonLabel);
    m_lowLayout1->addWidget(m_radVisibleUavsLonSlider);

    m_antennaPointLatLabel  = new QLabel("antenna PointLat Uavs");
    m_antennaPointLatSlider = new QSlider(Qt::Horizontal);
    m_antennaPointLatSlider->setSingleStep(1);
    m_antennaPointLatSlider->setTickPosition(QSlider::TicksRight);

    m_antennaPointLonLabel  = new QLabel("antenna PointLon Uavs");
    m_antennaPointLonSlider = new QSlider(Qt::Horizontal);
    m_antennaPointLonSlider->setSingleStep(1);
    m_antennaPointLonSlider->setTickPosition(QSlider::TicksRight);

    m_uavsAntennaHeightLabel  = new QLabel("antenna Height Uavs");
    m_uavsAntennaHeightSlider = new QSlider(Qt::Horizontal);
    m_uavsAntennaHeightSlider->setSingleStep(1);
    m_uavsAntennaHeightSlider->setTickPosition(QSlider::TicksRight);

    m_lowLayout2  = new QHBoxLayout;
    m_lowLayout2->addWidget(m_antennaPointLatLabel);
    m_lowLayout2->addWidget(m_antennaPointLatSlider);
    m_lowLayout2->addWidget(m_antennaPointLonLabel);
    m_lowLayout2->addWidget(m_antennaPointLonSlider);
    m_lowLayout2->addWidget(m_uavsAntennaHeightLabel);
    m_lowLayout2->addWidget(m_uavsAntennaHeightSlider);

    m_structUavsGlWidget = new structUavsGlWidget();
    m_structUavsGlWidget->setMaximumHeight(775);
    m_structUavsGlWidget->setMinimumHeight(775);
    vLayout->addWidget(m_structUavsGlWidget);
    vLayout->addLayout(m_lowLayout1);
    vLayout->addLayout(m_lowLayout2);
    setLayout(vLayout);

    connect(m_accomplishment, &Accomplishment::signalFinalSamplingInputDataThread, this, &structUavsWidget::slotFinalSamplingInputDataThread);
    connect(m_accomplishment, &Accomplishment::signalDefinedUavsAreaVisibility,    this, &structUavsWidget::slotDefinedUavsAreaVisibility);

    connect(m_radVisibleUavsLatSlider,   &QSlider::valueChanged, this, &structUavsWidget::setRadVisibleUavsLat);
    connect(m_radVisibleUavsLonSlider,   &QSlider::valueChanged, this, &structUavsWidget::setRadVisibleUavsLon);
    connect(m_antennaPointLatSlider,     &QSlider::valueChanged, this, &structUavsWidget::setAntennaPointLat);
    connect(m_antennaPointLonSlider,     &QSlider::valueChanged, this, &structUavsWidget::setAntennaPointLon);
    connect(m_uavsAntennaHeightSlider, &QSlider::valueChanged, this, &structUavsWidget::setUavsAntennaHeight);

    connect(m_structUavsGlWidget, &structUavsGlWidget::signalFixAreaUavsVisibility, this, &structUavsWidget::slotFixAreaUavsVisibility);

    controlsVisible(false);
}

structUavsWidget::~structUavsWidget(){}

//получаем окончательный на последний момент список имеющихся для работы hgt-файлов
void structUavsWidget::slotFinalSamplingInputDataThread(const std::vector<std::string>& uavsHgtNamesVector)
{
    //передаем список всех имеющихся из рассмотрения hgt файлов в класс MainWindow
    emit signalSetupUavsHgtCurrentName(uavsHgtNamesVector);
}

//начинаем визуализацию искомого разультата
void structUavsWidget::slotDefinedUavsAreaVisibility()
{
    //полученные и неиспорченные данные словаря m_accomplishment->m_thread->m_uavsInfoDataMap
    //по ключу m_uavsHgtName передаем в класс графической иллюстрации искомого результата structUavsGraph
    //посредством его публичной функции representUavsAreaVisibility
    //и вследствие этого происходит требуемая графическая иллюстрация искомого резудьтата в OpenGl

    m_structUavsGlWidget->representUavsAreaVisibility(m_accomplishment->m_thread->m_uavsInfoDataMap[m_uavsHgtName]);
}

//территория на которой будет рещаться поставленная задача определена
//функция m_accomplishment->definingUavsAreaVisibility сигнализирует о начале выполнения решения поставленной задачи
void structUavsWidget::slotFixAreaUavsVisibility()
{
    m_accomplishment->definingUavsAreaVisibility(m_uavsHgtName);
}

//активируем контролы задания начальных параметров и представления графичечкого трехмерного результата
void structUavsWidget::controlsVisible(bool visible)
{
    m_radVisibleUavsLatLabel->setVisible(visible);
    m_radVisibleUavsLatSlider->setVisible(visible);
    m_radVisibleUavsLonLabel->setVisible(visible);
    m_radVisibleUavsLonSlider->setVisible(visible);

    m_antennaPointLatLabel->setVisible(visible);
    m_antennaPointLatSlider->setVisible(visible);
    m_antennaPointLonLabel->setVisible(visible);
    m_antennaPointLonSlider->setVisible(visible);
    m_uavsAntennaHeightLabel->setVisible(visible);
    m_uavsAntennaHeightSlider->setVisible(visible);
}

//удаляем всю информацию о пока имеющимся hgt файле с коротким именем uavsHgtName
//из словаря m_accomplishment->m_thread->m_uavsInfoDataMap
void structUavsWidget::slotEraseUavsInfoDataMap(const std::string& uavsName)
{
    m_accomplishment->m_thread->m_uavsInfoDataMap.erase(uavsName);
}

//определяем всю информацию о скаченных hgt файлах
void structUavsWidget::setupUavsHgtInfo(const QStringList& filesUavsHgtNames)
{
    if (filesUavsHgtNames.size() > 0) m_accomplishment->createUavsHgtData(filesUavsHgtNames);
}

//управляем слайдерами, по которым определяются начальные данные
void structUavsWidget::fillSlider(QPointer<QSlider> slider, int min, int max, int value)
{
    slider->setRange(min, max);
    slider->setValue(value);
}

//фиксируем короткое имя выбранного hgt файла и устанавливаем всю входную и графическую информацию,
//связанную с данными этого файла в соответствии со словарем m_accomplishment->m_thread->m_uavsInfoDataMap
void structUavsWidget::setUavsName(std::string uavsHgtName)
{
    m_changeUavsHgtName = true;
    m_uavsHgtName = uavsHgtName;

    if (m_uavsHgtName != "")
    {
        m_deltaLat = dimDegKm/(m_accomplishment->m_thread->m_uavsInfoDataMap[m_uavsHgtName].spaceDimLat)*m_accomplishment->m_thread->m_uavsInfoDataMap[m_uavsHgtName].cosLat;
        m_deltaLon = dimDegKm/(m_accomplishment->m_thread->m_uavsInfoDataMap[m_uavsHgtName].spaceDimLon);

        controlsVisible(true);

        fillSlider(m_radVisibleUavsLatSlider, minRadVisible, maxRadLatVisible, m_accomplishment->m_thread->m_uavsInfoDataMap[m_uavsHgtName].radVisibleUavsLat);
        m_radVisibleUavsLatLabel->setText(QString("radius of visibility on Lat direction ") + QString("%1 km.").arg(m_radVisibleUavsLatSlider->value()*m_deltaLat, 0, 'f', 3));

        fillSlider(m_radVisibleUavsLonSlider, minRadVisible, maxRadLonVisible, m_accomplishment->m_thread->m_uavsInfoDataMap[m_uavsHgtName].radVisibleUavsLon);
        m_radVisibleUavsLonLabel->setText(QString("radius of visibility on Lon direction ") + QString("%1 km.").arg(m_radVisibleUavsLonSlider->value()*m_deltaLon, 0, 'f', 3));

        fillSlider(m_antennaPointLatSlider, 0, m_accomplishment->m_thread->m_uavsInfoDataMap[m_uavsHgtName].spaceDimLat-1, m_accomplishment->m_thread->m_uavsInfoDataMap[m_uavsHgtName].antennaPointLatLon.first);
        m_antennaPointLatLabel->setText(QString("antenna PointLat Uavs ") + QString("%1 km.").arg(m_antennaPointLatSlider->value()*m_deltaLat, 0, 'f', 3));

        fillSlider(m_antennaPointLonSlider, 0, m_accomplishment->m_thread->m_uavsInfoDataMap[m_uavsHgtName].spaceDimLon-1, m_accomplishment->m_thread->m_uavsInfoDataMap[m_uavsHgtName].antennaPointLatLon.second);
        m_antennaPointLonLabel->setText(QString("antenna PointLon Uavs ") + QString("%1 km.").arg(m_antennaPointLonSlider->value()*m_deltaLon, 0, 'f', 3));

        fillSlider(m_uavsAntennaHeightSlider,minAntennaHeight, maxAntennaHeight, m_accomplishment->m_thread->m_uavsInfoDataMap[m_uavsHgtName].uavsAntennaHeight);
        m_uavsAntennaHeightLabel->setText(QString("antenna Height Uavs ") + QString("%1 m.").arg(m_uavsAntennaHeightSlider->value()));

        m_accomplishment->inUavsRectLat(m_uavsHgtName);
        m_accomplishment->inUavsRectLon(m_uavsHgtName);
        m_accomplishment->fnUavsRectLat(m_uavsHgtName);
        m_accomplishment->fnUavsRectLon(m_uavsHgtName);
        m_accomplishment->maxUavsAbsHRect(m_uavsHgtName);

        m_structUavsGlWidget->fixAreaUavs(m_accomplishment->m_thread->m_uavsInfoDataMap[m_uavsHgtName]);
    }
    else
    {
        //в этом случае нет никаких имеющихся для рассмотрения файлов hgt
        m_structUavsGlWidget->clearOpenGlResult();
        controlsVisible(false);

        m_deltaLat = 0.0;
        m_deltaLon = 0.0;
    }

    m_changeUavsHgtName = false;
}

//задаем радиус максимальной радиовидимости по X направлению из точки расположения антены беспилотника
//и определяем все соответствующие с ним входные параметры, необходимые для решения поставленной задачи
void structUavsWidget::setRadVisibleUavsLat(int value)
{
    if (m_changeUavsHgtName == false)
    {
        m_accomplishment->m_thread->m_uavsInfoDataMap[m_uavsHgtName].radVisibleUavsLat = value;
        m_accomplishment->inUavsRectLat(m_uavsHgtName);
        m_accomplishment->fnUavsRectLat(m_uavsHgtName);
        m_radVisibleUavsLatLabel->setText(QString("radius of visibility on Lat direction ") + QString("%1 km.").arg(value*m_deltaLat, 0, 'f', 3));
        m_structUavsGlWidget->fixAreaUavs(m_accomplishment->m_thread->m_uavsInfoDataMap[m_uavsHgtName]);
    }
}

//заданем радиус максимальной радиовидимости по Y направлению из точки расположения антены беспилотника
//и определяем все соответствующие с ним входные параметры, необходимые для решения поставленной задачи
void structUavsWidget::setRadVisibleUavsLon(int value)
{
    if (m_changeUavsHgtName == false)
    {
        m_accomplishment->m_thread->m_uavsInfoDataMap[m_uavsHgtName].radVisibleUavsLon = value;
        m_accomplishment->inUavsRectLon(m_uavsHgtName);
        m_accomplishment->fnUavsRectLon(m_uavsHgtName);
        m_radVisibleUavsLonLabel->setText(QString("radius of visibility on Lon direction ") + QString("%1 km.").arg(value*m_deltaLon, 0, 'f', 3));
        m_structUavsGlWidget->fixAreaUavs(m_accomplishment->m_thread->m_uavsInfoDataMap[m_uavsHgtName]);
    }
}

//задаем X координаты точки расположения антены беспилотника
//и определяем все соответствующие с ней входные параметры, необходимые для решения поставленной задачи
void structUavsWidget::setAntennaPointLat(int value)
{
    if (m_changeUavsHgtName == false)
    {
        m_accomplishment->m_thread->m_uavsInfoDataMap[m_uavsHgtName].antennaPointLatLon.first = value;
        m_accomplishment->inUavsRectLat(m_uavsHgtName);
        m_accomplishment->fnUavsRectLat(m_uavsHgtName);
        m_accomplishment->maxUavsAbsHRect(m_uavsHgtName);
        m_antennaPointLatLabel->setText(QString("antenna PointLat Uavs ") + QString("%1 km.").arg(value*m_deltaLat, 0, 'f', 3));
        m_structUavsGlWidget->fixAreaUavs(m_accomplishment->m_thread->m_uavsInfoDataMap[m_uavsHgtName]);
    }
}

//задаем Y координаты точки расположения антены беспилотника
//и определяем все соответствующие с ней входные параметры, необходимые для решения поставленной задачи
void structUavsWidget::setAntennaPointLon(int value)
{
    if (m_changeUavsHgtName == false)
    {
        m_accomplishment->m_thread->m_uavsInfoDataMap[m_uavsHgtName].antennaPointLatLon.second = value;
        m_accomplishment->inUavsRectLon(m_uavsHgtName);
        m_accomplishment->fnUavsRectLon(m_uavsHgtName);
        m_accomplishment->maxUavsAbsHRect(m_uavsHgtName);
        m_antennaPointLonLabel->setText(QString("antenna PointLon Uavs ") + QString("%1 km.").arg(value*m_deltaLon, 0, 'f', 3));
        m_structUavsGlWidget->fixAreaUavs(m_accomplishment->m_thread->m_uavsInfoDataMap[m_uavsHgtName]);
    }
}

//задаем высоту антены беспилотника относительно уровня моря или поверхности земли
//и определяем все соответствующие с ней входные параметры, необходимые для решения поставленной задачи
void structUavsWidget::setUavsAntennaHeight(int value)
{
    if (m_changeUavsHgtName == false)
    {
        m_accomplishment->m_thread->m_uavsInfoDataMap[m_uavsHgtName].uavsAntennaHeight = value;
        m_uavsAntennaHeightLabel->setText(QString("antenna Height Uavs ") + QString("%1 m.").arg(value));
        m_accomplishment->maxUavsAbsHRect(m_uavsHgtName);
        m_structUavsGlWidget->fixAreaUavs(m_accomplishment->m_thread->m_uavsInfoDataMap[m_uavsHgtName]);
    }
}
