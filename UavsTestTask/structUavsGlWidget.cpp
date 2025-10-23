#include "structUavsGlWidget.h"
#include "iostream"

structUavsGlWidget::structUavsGlWidget(){}

structUavsGlWidget::~structUavsGlWidget(){ if (m_uavsPixels != nullptr) delete [] m_uavsPixels;}

//фиксируем территорию в которой находится беспилотник в OpenGL
void structUavsGlWidget::fixAreaUavs(const st_uavsInfoData& uavsInfoData)
{
    //размеры делений в километрах по горизонтальным осям X и Z
    m_deltaLat =(dimDegKm/uavsInfoData.spaceDimLat)*uavsInfoData.cosLat;
    m_deltaLon = dimDegKm/uavsInfoData.spaceDimLon;

    m_uavsAntennaPosLat = uavsInfoData.antennaPointLatLon.first;
    m_uavsAntennaPosLon = uavsInfoData.antennaPointLatLon.second;
    m_uavsAbsHeight   = uavsInfoData.maxUavsAbsHRect;

    m_mainInfoData = (
        QString::fromStdString("antenna PointLat Uavs") + QString::fromStdString(" ") + QString::number(m_uavsAntennaPosLat*m_deltaLat) + QString::fromStdString(" km ") +
        QString::fromStdString("antenna PointLon Uavs") + QString::fromStdString(" ") + QString::number(m_uavsAntennaPosLon*m_deltaLon) + QString::fromStdString(" km ") +
        QString::fromStdString("uavs Abs Height")     + QString::fromStdString(" ") + QString::number(m_uavsAbsHeight)   + QString::fromStdString(" m") +
        QString::fromStdString(" (местоположение беспилотника помечено малым красным прямоугольником) ")
    ).toStdString();

    if ((m_uavsWidth != uavsInfoData.spaceDimLat) || (m_uavsHeight != uavsInfoData.spaceDimLon))
    {
        m_uavsWidth  = uavsInfoData.spaceDimLat;
        m_uavsHeight = uavsInfoData.spaceDimLon;
    }

    //начинаем расчет области радиовидимости
    emit signalFixAreaUavsVisibility();
}

//фиксируем положение полученной области радиовидимости с бпла в OpenGL
void structUavsGlWidget::representUavsAreaVisibility(const st_uavsInfoData& uavsInfoData)
{
    //определяем максимальный размер области радиовидимости с бпла по X направлению
    //(на основании заданных параметров пользовательского интерфейса)
    int uavsRectWidth  = uavsInfoData.fnUavsRectLat - uavsInfoData.inUavsRectLat + 1;

    if (m_uavsPixels != nullptr) delete [] m_uavsPixels;
    m_uavsPixels = new GLubyte [4*m_uavsWidth*m_uavsHeight]{0};

    //фиксируем искомую область радиовидимости
    for (int i=uavsInfoData.inUavsRectLat; i <= uavsInfoData.fnUavsRectLat; i++)
    {
        for (int j=uavsInfoData.inUavsRectLon; j <= uavsInfoData.fnUavsRectLon; j++)
        {
            if (uavsInfoData.vectorMaskUavsRect[(i-uavsInfoData.inUavsRectLat)+(j-uavsInfoData.inUavsRectLon)*uavsRectWidth] == 1)
            {
                m_uavsPixels[4*m_uavsWidth*j+4*i+0] = 127;
                m_uavsPixels[4*m_uavsWidth*j+4*i+1] = 127;
                m_uavsPixels[4*m_uavsWidth*j+4*i+2] = 127;
                m_uavsPixels[4*m_uavsWidth*j+4*i+3] = 127;
            }
        }
    }

    //фиксируем местоположение беспилотника жирной красной точкой
    for (int  i = -radPointUavs; i <= radPointUavs; i++)
    {
        for (int j = -radPointUavs; j <= radPointUavs; j++)
        {
            if ( (uavsInfoData.antennaPointLatLon.first + i >=0)                &&
                 (uavsInfoData.antennaPointLatLon.first + i <= m_uavsWidth-1)   &&
                 (uavsInfoData.antennaPointLatLon.second + j >=0)               &&
                 (uavsInfoData.antennaPointLatLon.second + j <= m_uavsHeight-1) )
            {
                m_uavsPixels[4*m_uavsWidth*(uavsInfoData.antennaPointLatLon.second + j)+4*(uavsInfoData.antennaPointLatLon.first + i)+0] = 255;
                m_uavsPixels[4*m_uavsWidth*(uavsInfoData.antennaPointLatLon.second + j)+4*(uavsInfoData.antennaPointLatLon.first + i)+1] = 0;
                m_uavsPixels[4*m_uavsWidth*(uavsInfoData.antennaPointLatLon.second + j)+4*(uavsInfoData.antennaPointLatLon.first + i)+2] = 0;
                m_uavsPixels[4*m_uavsWidth*(uavsInfoData.antennaPointLatLon.second + j)+4*(uavsInfoData.antennaPointLatLon.first + i)+3] = 0;
            }
        }
    }

    update();
}

void structUavsGlWidget::initializeGL()
{
    initializeOpenGLFunctions();
    glClearColor(0.0, 0.0, 0.0, 1.0);

    glEnable(GL_DEPTH_TEST);
    glShadeModel(GL_FLAT);
    glEnable(GL_CULL_FACE);
    glEnable(GL_TEXTURE_2D);

    glEnableClientState(GL_VERTEX_ARRAY);
    glEnableClientState(GL_TEXTURE_COORD_ARRAY);
}

void structUavsGlWidget::resizeGL(int nWidth, int nHeight)
{
     glMatrixMode(GL_PROJECTION);
     glLoadIdentity();
     glOrtho(-1.0, 1.0, -1.0, 1.0, -1.0, 1.0);
     glViewport(0, 0, (GLint)nWidth, (GLint)nHeight);  

     m_glWidth  = nWidth;
     m_glHeight = nHeight;
}

void structUavsGlWidget::paintGL()
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    if ( m_uavsWidth > 0 && m_uavsHeight > 0)
    {
        //иллюстрация самого результата в виде текстуры
        glBindTexture(GL_TEXTURE_2D, 0);
        glTexImage2D(GL_TEXTURE_2D, 0, 3, (GLsizei)m_uavsWidth, (GLsizei)m_uavsHeight, 0, GL_RGBA, GL_UNSIGNED_BYTE, m_uavsPixels);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);

        glEnable(GL_TEXTURE_2D);
        glBegin(GL_TRIANGLE_STRIP);

        glTexCoord2f(0.0f, 0.0f);
        glVertex4f(-0.5, -0.75, 1.0f, 1.0f);

        glTexCoord2f(1.0f, 0.0f);
        glVertex4f(0.5, -0.75, 1.0f, 1.0f);

        glTexCoord2f(1.0f, 1.0f);
        glVertex4f( 0.5,  0.75, 1.0f, 1.0f);

        glTexCoord2f(0.0f, 1.0f);
        glVertex4f(-0.5, 0.75, 1.0f, 1.0f);

        glTexCoord2f(0.0f, 0.0f);
        glVertex4f(-0.5, -0.75, 1.0f, 1.0f);

        glEnd();
        glDisable(GL_TEXTURE_2D);
        /////////////////////////


        glBegin(GL_LINES);
            //линия оси долготы
            glVertex3d(-0.5, -0.75, 1.0);
            glColor3d(  1.0,               1.0, 1.0);
            glVertex3d( 0.5, -0.75 , 1.0);
            glColor3d ( 1.0,               1.0, 1.0);

            //линия оси широты
            glVertex3d( -0.5, 0.75 , 1.0);
            glColor3d ( 1.0,               1.0, 1.0);
            glVertex3d(-0.5, -0.75, 1.0);
            glColor3d ( 1.0,               1.0, 1.0);
        glEnd();
        ////////////////////////

        //разметочные линии
        glBegin(GL_LINES);
        //c левой стороны (по долготе)
        for (int i = 0; i < NLon; i++)
        {
            glVertex3d(-0.5,  -0.75 + 1.5*i/(NLon-1), 1.0);
            glColor3d(  1.0,               1.0, 1.0);
            glVertex3d(-0.55, -0.75 + 1.5*i/(NLon-1), 1.0);
            glColor3d ( 1.0,               1.0, 1.0);
        }

        //cнизу (по широте)
        for (int i = 0; i < NLat; i++)
        {
            glVertex3d(-0.5 + 1.0*i/(NLat-1), -0.75, 1.0);
            glColor3d(  1.0,               1.0, 1.0);
            glVertex3d(-0.5 + 1.0*i/(NLat-1), -0.8, 1.0);
            glColor3d ( 1.0,               1.0, 1.0);
        }
        glEnd();

        //Выводим фундаментальную информацию поверх opengl
        QPainter painter(this);
        //Заголовок
        painter.setPen(QPen(Qt::white));
        painter.drawText(50, 50, QString::fromStdString(m_mainInfoData));

        //размерности по долготе
        for (int count = 0; count < NLon; count++)
            painter.drawText(m_glWidth/4-100, (m_glHeight*7/8)-65*count, QString("%1").arg(count*(m_uavsHeight-1)*m_deltaLon/(NLon-1), 0, 'f', 3));
        painter.drawText(m_glWidth/4-150,  m_glHeight/2, QString::fromStdString("km (долгота)"));

        //размерности по широте
        for (int count = 0; count <= NLat-1; count++)
            painter.drawText(count*(100) + m_glWidth/4,  m_glHeight-60, QString("%1").arg(count*(m_uavsWidth-1)*m_deltaLat/(NLat-1), 0, 'f', 3) );

        painter.drawText(m_glWidth/2,  m_glHeight-40, QString::fromStdString("km (широта)"));
        //////////////////////////////////////////////////
    }
}

//очищаем графическую информацию
void structUavsGlWidget::clearOpenGlResult()
{
    m_uavsWidth  = 0;
    m_uavsHeight = 0;

    update();
}
