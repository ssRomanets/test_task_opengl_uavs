#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QCoreApplication>
#include <QAction>
#include <QMenuBar>
#include <QMainWindow>
#include <QPointer>
#include <QFileDialog>
#include <QVBoxLayout>
#include <QLabel>
#include <QSlider>
#include <QProgressBar>
#include <QPushButton>

#include "structUavsWidget.h"

//основное окно
class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = 0);
    ~MainWindow();

public slots:
    //слот определения первоначально рассматриваемого hgt файла
    //и списка всех загруженных для рассмотрения hgt-файлов
    void slotSetupUavsCurrentName(std::vector<std::string> uavsNamesVector);

    //слот индикации процесса загрузки и обработки данных по всем недавно загруженным hgt файлам
    void receiveProgressData(int progressPos, int progressMax);

protected:
    //функция безопасного выхода из программы
    void closeEvent(QCloseEvent *event) override;

private:
    //функция создания основных действий
    void createActions();
    //функция создания действий по загруженым hgt файлам
    void createActionsHgtFilesMenu();

private slots:
    //слот загрузки новых файлов hgt
    void openHgtFiles();
    //слот активации данных по любому выбранному имеющемуся hgt файлу
    void openRecentHgtFile();

    //слот удаления из рассмотрения всех загруженных hgt файлов
    void deleteAllHgtFiles();
    //слот удаления из рассмотрения выбранного hgt файла
    void deleteSelectedHgtFile();

    //слот активации данных выбранного hgt файла
    void changeUavs(int uavsId);
    //слот выбора hgt файла по слайдеру m_uavsTransitSlider справа налево
    void leftChangeUavs();
    //слот выбора hgt файла по слайдеру m_uavsTransitSlider слева направо
    void rightChangeUavs();

signals:
    //сигнал на удаление данных по загруженному hgt файлу с коротким именем fileName из словаря
    //m_structUavsWidget->m_accomplishment->m_thread->m_uavsInfoDataMap
    void signalEraseUavsInfoDataMap(const std::string& fileName);

private:
    //функция удаления всей информации hgt файла с коротким именем fileName, который исключается из рассмотрения
    void deleteHgtFile(const std::string& fileName);

    //функция активации слайдера прохода по всем загруженным hgt файлам
    void setupUavsSliderSetup(int m_uavsId, int rdgsCount);
    //функция активации контролов по проходу по всем имеющимся hgt-файлам
    void uavsTransitControlsVisible(bool visible);

    //функция активации контролов по проходу и переборке по всем имеющимся hgt-файлам
    void setupUavsControls();
    
private:
    //меню действий по активации к рассмотрению любого из всех загруженных hgt-файлов
    QPointer<QMenu>   m_recentHgtFilesUavsMenu;
    //меню действий по удалению из рассмотрения любого из всех загруженных hgt-файлов
    QPointer<QMenu>   m_deleteHgtFilesUavsMenu;

    //Индикатор обработки данных по последним загруженным hgt-файлам
    QPointer<QProgressBar> m_progressBar {new QProgressBar};

    QPointer<QWidget>      m_mainWidget;
    QPointer<QVBoxLayout>  m_mainLayout;

    QPointer<QHBoxLayout>  m_lowLayout;

    //надпись имени рассматриваемого загруженного hgt файла
    QPointer<QLabel>      m_uavsCurrentNameLabel;

    //слайдер прохода по всему списку загруженных hgt-файлов
    QPointer<QSlider>     m_uavsTransitSlider;

    //кнопка прохода по всему списку загруженных hgt-файлов справа налево
    QPointer<QPushButton> m_leftUavsTransitButton;
    //кнопка прохода по всему списку загруженных hgt-файлов слева направо
    QPointer<QPushButton> m_rightUavsTransitButton;

    //вектор-список всех загруженных для рассмотрения hgt-файлов
    std::vector<std::string>  m_uavsNamesVector;

    //вектор-список действий по активации к рассмотрению любого из всех загруженных hgt-файлов
    std::vector<QPointer<QAction>> m_recentUavsHgtFilesActsVector;
    //вектор-список действий по удалению из рассмотрения любого из всех загруженных hgt-файлов
    std::vector<QPointer<QAction>> m_deleteUavsHgtFilesActsVector;

    QPointer<structUavsWidget>  m_structUavsWidget  {new structUavsWidget(this)};

    //имя загруженного рассматриваемого hgt файла
    std::string m_uavsCurrentName{""};

};

#endif // MAINWINDOW_H
