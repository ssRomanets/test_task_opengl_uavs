#ifndef STRUCTUAVSGRAPH_H
#define STRUCTUAVSGRAPH_H

#include "uavsData.h"

#include <QPainter>
#include <QPen>
#include <QOpenGLWidget>
#include <QOpenGLFunctions_3_3_Core>

//класс графической иллюстрации искомого результата
class structUavsGlWidget : public QOpenGLWidget, protected QOpenGLFunctions_3_3_Core
{
    Q_OBJECT
    
public:
    using QOpenGLWidget::QOpenGLWidget;
    explicit structUavsGlWidget();
    ~structUavsGlWidget();

    //функция фиксации территории в которой находится беспилотник в OpenGL
    void fixAreaUavs(const st_uavsInfoData& uavsInfoData);

    //функция фиксации положения полученной области радиовидимости с бпла в OpenGL
    void representUavsAreaVisibility(const st_uavsInfoData& uavsInfoData);

    //функция очищения графической информации
    void clearOpenGlResult();

signals:
    //сигнал начала проведения расчета области радиовидимости
    void signalFixAreaUavsVisibility();

protected:
    void initializeGL() override;
    void paintGL() override;
    void resizeGL(int width, int height) override;

private:
    GLubyte* m_uavsPixels {nullptr};

    //размер текстуры по широте
    int m_uavsWidth {0};
    //размер текстуры по  долготе
    int m_uavsHeight{0};

    //графическая ширина opengl формата
    int m_glWidth {0};
    //графическая высота opengl формата
    int m_glHeight{0};

    //размер делений в километрах по широте
    double m_deltaLat;
    //размер делений в километрах по долготе
    double m_deltaLon;

    //местоположение антены по широте
    int m_uavsAntennaPosLat {0};
    //местоположение антены по долготе
    int m_uavsAntennaPosLon {0};
    //высота беспилотника над уровнем моря
    int m_uavsAbsHeight   {0};

    //основная информация в виде заголовка
    std::string m_mainInfoData;
};

#endif // STRUCTUAVSGRAPH_H
