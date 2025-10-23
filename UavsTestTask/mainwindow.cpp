#include "mainwindow.h"
#include "iostream"

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent)
{
    //в сигнально слотовом соединении можно использовать std::string
    qRegisterMetaType<std::string>("std::string");
    //в сигнально слотовом соединении можно использовать std::vector<std::string>
    qRegisterMetaType<std::vector<std::string>>("std::vector<std::string>");

    createActions();

    m_uavsCurrentNameLabel = new QLabel("");
    m_uavsTransitSlider = new QSlider(Qt::Horizontal);
    m_uavsTransitSlider->setSingleStep(1);
    m_uavsTransitSlider->setTickPosition(QSlider::TicksRight);

    m_leftUavsTransitButton  = new QPushButton(tr("<-"), this);
    m_rightUavsTransitButton = new QPushButton(tr("->"), this);

    m_lowLayout  = new QHBoxLayout;

    m_lowLayout->addWidget(m_uavsCurrentNameLabel);
    m_lowLayout->addWidget(m_leftUavsTransitButton);
    m_lowLayout->addWidget(m_uavsTransitSlider);
    m_lowLayout->addWidget(m_rightUavsTransitButton);

    m_mainWidget = new QWidget();
    m_mainLayout = new QVBoxLayout;
    m_mainLayout->addWidget(m_structUavsWidget);
    m_mainLayout->addLayout(m_lowLayout);
    m_mainWidget->setLayout(m_mainLayout);

    uavsTransitControlsVisible(false);

    setCentralWidget(m_mainWidget);

    connect(m_structUavsWidget, &structUavsWidget::signalSetupUavsHgtCurrentName, this, &MainWindow::slotSetupUavsCurrentName);
    connect(m_structUavsWidget->m_accomplishment->m_thread, &accomplishmentThread::sendProgressData,      this, &MainWindow::receiveProgressData);

    connect(this, &MainWindow::signalEraseUavsInfoDataMap, m_structUavsWidget, &structUavsWidget::slotEraseUavsInfoDataMap);

    connect(m_uavsTransitSlider,      &QSlider::valueChanged, this, &MainWindow::changeUavs);
    connect(m_leftUavsTransitButton,  &QPushButton::clicked,  this, &MainWindow::leftChangeUavs);
    connect(m_rightUavsTransitButton, &QPushButton::clicked,  this, &MainWindow::rightChangeUavs);
}

MainWindow::~MainWindow()
{
}

//Создаем основные действия
void MainWindow::createActions()
{
    QPointer<QMenu> fileMenu {menuBar()->addMenu(tr("&Файл"))};

    QPointer<QAction> openHgtAct {new QAction(tr("Открыть hgt файлы..."), this)};
    connect(openHgtAct, &QAction::triggered, this, &MainWindow::openHgtFiles);
    fileMenu->addAction(openHgtAct);
    
    QPointer<QAction> deleteAllUavsAct {new QAction(tr("&Удалить все радарограммы"), this)};
    connect(deleteAllUavsAct, &QAction::triggered, this, &MainWindow::deleteAllHgtFiles);
    fileMenu->addAction(deleteAllUavsAct);
    
    fileMenu->addSeparator();

    m_recentHgtFilesUavsMenu = fileMenu->addMenu(tr("Недавние..."));
    m_deleteHgtFilesUavsMenu = fileMenu->addMenu(tr("Удалить..."));

    QPointer<QAction> closeAct {fileMenu->addAction(tr("&Закрыть"), this, &MainWindow::close)};
    closeAct->setShortcut(tr("Ctrl+W"));
    closeAct->setStatusTip(tr("Закрыть это окно"));
}

//создаем действия по загруженым hgt файлам (рассмотрение и удаление)
void MainWindow::createActionsHgtFilesMenu()
{
    m_recentHgtFilesUavsMenu->clear();
    m_deleteHgtFilesUavsMenu->clear();

    m_recentUavsHgtFilesActsVector.resize(m_uavsNamesVector.size());
    m_deleteUavsHgtFilesActsVector.resize(m_uavsNamesVector.size());

    for (int i = 0; i < m_uavsNamesVector.size(); i++)
    {
        m_recentUavsHgtFilesActsVector[i] = m_recentHgtFilesUavsMenu->addAction(QString::fromStdString(m_uavsNamesVector[i]), this, &MainWindow::openRecentHgtFile);
        m_recentUavsHgtFilesActsVector[i]->setData(QString::fromStdString(m_uavsNamesVector[i]));
        m_recentUavsHgtFilesActsVector[i]->setVisible(true);

        m_deleteUavsHgtFilesActsVector[i] =  m_deleteHgtFilesUavsMenu->addAction(QString::fromStdString(m_uavsNamesVector[i]), this, &MainWindow::deleteSelectedHgtFile);
        m_deleteUavsHgtFilesActsVector[i]->setData(QString::fromStdString(m_uavsNamesVector[i]));
        m_deleteUavsHgtFilesActsVector[i]->setVisible(true);
    }
}

//определяем новый рассматриваемый hgt файл по его короткому имени новый список всех имеющихся для рассмотрения hgt-файлов
void MainWindow::slotSetupUavsCurrentName(std::vector<std::string> uavsNamesVector)
{
    m_uavsNamesVector.swap(uavsNamesVector);
    std::sort(m_uavsNamesVector.begin(), m_uavsNamesVector.end());
    m_uavsCurrentName = m_uavsNamesVector.at(0);
    m_uavsCurrentNameLabel->setText(QString::fromStdString(m_uavsCurrentName));
    m_structUavsWidget->setUavsName(m_uavsCurrentName);
    setupUavsControls();
}

//загружаем новые hgt файлы
void MainWindow::openHgtFiles()
{
    QStringList filesUavsNamesHgt = QFileDialog::getOpenFileNames(this, tr("Select Multiple Files"), QCoreApplication::applicationDirPath(), tr("Image Files(*.hgt)"));
    m_structUavsWidget->setupUavsHgtInfo(filesUavsNamesHgt);
}

//активируем данные по любому выбранному hgt файлу из имеющихся
void MainWindow::openRecentHgtFile()
{
    if (const QAction *action = qobject_cast<const QAction *>(sender()))
    {
        m_uavsCurrentName = action->data().toString().toStdString();
        auto vectorStringIt = std::find_if( m_uavsNamesVector.begin(), m_uavsNamesVector.end(), [&](const std::string& stringValue) { return (stringValue == m_uavsCurrentName); });
        setupUavsSliderSetup(std::distance(m_uavsNamesVector.begin(), vectorStringIt), m_uavsNamesVector.size());
    }
}

//удаляем из рассмотрения все загруженные hgt файлы
void MainWindow::deleteAllHgtFiles()
{
    for (int count = 0; count < m_uavsNamesVector.size(); count++)   emit signalEraseUavsInfoDataMap(m_uavsNamesVector[count]);

    m_uavsNamesVector.clear();
    createActionsHgtFilesMenu();

    m_uavsCurrentName = "";
    m_structUavsWidget->setUavsName(m_uavsCurrentName);
    uavsTransitControlsVisible(false);
}

//удаляем из рассмотрения выбранный hgt файл
void MainWindow::deleteSelectedHgtFile()
{
    if (const QAction* action = qobject_cast<const QAction*>(sender())) deleteHgtFile(action->data().toString().toStdString());
}

//удаляем всю информацию hgt файла с коротким именем fileName, который исключается из рассмотрения
void MainWindow::deleteHgtFile(const std::string& fileName)
{
    m_recentUavsHgtFilesActsVector.resize(0);
    m_deleteUavsHgtFilesActsVector.resize(0);

    emit signalEraseUavsInfoDataMap(fileName);

    auto vectorPairsIt = std::find_if(m_uavsNamesVector.begin(), m_uavsNamesVector.end(), [&](const std::string& stringValue) { return (stringValue == fileName); });
    m_uavsNamesVector.erase(vectorPairsIt);

    createActionsHgtFilesMenu();

    if (m_uavsNamesVector.size()>1)
    {
        if (fileName == m_uavsCurrentName)
        {
            m_uavsCurrentName = m_uavsNamesVector[0];
            m_uavsCurrentNameLabel->setText(QString::fromStdString(m_uavsCurrentName));
            m_structUavsWidget->setUavsName(m_uavsCurrentName);
        }
        setupUavsSliderSetup(0, m_uavsNamesVector.size());
    }
    else
    {
        if (m_uavsNamesVector.size() == 1)
        {
            m_uavsCurrentName = m_uavsNamesVector[0];
            m_uavsCurrentNameLabel->setText(QString::fromStdString(m_uavsCurrentName));
        }
        else     m_uavsCurrentName = "";
        m_structUavsWidget->setUavsName(m_uavsCurrentName);

        uavsTransitControlsVisible(false);
    }
}

//активируем контролы по проходу и переборке по всем имеющимся hgt-файлам
void MainWindow::setupUavsControls()
{
    if (m_uavsNamesVector.size() > 1)
    {
        setupUavsSliderSetup(0, m_uavsNamesVector.size());
        uavsTransitControlsVisible(true);
    }
    else uavsTransitControlsVisible(false);

    createActionsHgtFilesMenu();
}

//активируем слайдер прохода по всем загруженным hgt файлам
void MainWindow::setupUavsSliderSetup(int uavsId, int uavsCount)
{
    m_uavsTransitSlider->setRange(0, uavsCount-1);
    m_uavsTransitSlider->setSingleStep(1);
    m_uavsTransitSlider->setValue(uavsId);
}

//активируем контролы по проходу по всем имеющимся hgt-файлам
void MainWindow::uavsTransitControlsVisible(bool visible)
{
    //если загруженный hgt файл только один, то активируем или деактивируем только контрол m_uavsCurrentNameLabel
    if (visible == false && m_uavsNamesVector.size() == 1) m_uavsCurrentNameLabel->setVisible(true);
    else                                                   m_uavsCurrentNameLabel->setVisible(visible);

    m_uavsTransitSlider->setVisible(visible);
    m_leftUavsTransitButton->setVisible(visible);
    m_rightUavsTransitButton->setVisible(visible);
}

//обеспечиваем безопасный выход из программы
void MainWindow::closeEvent(QCloseEvent *event)
{
    event->accept();
}

//обеспечиваем индикацию процесса загрузки и обработки данных по всем недавно загруженным hgt файлам
void MainWindow::receiveProgressData(int progressPos, int progressMax)
{
    if (progressPos == 0)
    {
        m_progressBar->setMinimum(progressPos);
        m_progressBar->setMaximum(progressMax);
        m_progressBar->setValue(progressPos);
        m_progressBar->show();
    }
    else if (progressPos != progressMax) m_progressBar->setValue(progressPos);
    else if (progressPos == progressMax) m_progressBar->close();
}

//активируем данные выбранного hgt файла
void MainWindow::changeUavs(int uavsId)
{
    m_uavsCurrentName = m_uavsNamesVector[uavsId];
    m_uavsCurrentNameLabel->setText(QString::fromStdString(m_uavsCurrentName));
    m_structUavsWidget->setUavsName(m_uavsCurrentName);
}

//выбираем для рассмотрения hgt файл по слайдеру m_uavsTransitSlider справа налево
void MainWindow::leftChangeUavs()
{
    int uavsId = m_uavsTransitSlider->value();
    if (uavsId-1 >=0)                               m_uavsTransitSlider->setValue(uavsId-1);
}

//выбираем для рассмотрения hgt файл по слайдеру m_uavsTransitSlider слева направо
void MainWindow::rightChangeUavs()
{
    int uavsId = m_uavsTransitSlider->value();
    if (uavsId+1 <= m_uavsTransitSlider->maximum()) m_uavsTransitSlider->setValue(uavsId+1);
}
