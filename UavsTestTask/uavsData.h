#ifndef UAVSDATA_H
#define UAVSDATA_H

#include <QPair>
#include <vector>
#include "transformation.h"

//структура входных данных
struct st_uavsInfoData {
    //массив входных данных по рельефу с любого hgt файла
    std::vector<int>                     vectorIntHeightData;
    //массив области точек по размерам загруженного файла hgt, в котором будет определяться искомая область радиовидимости с бпла
    std::vector<int>                     vectorMaskUavsRect;

    //начинальная точка по Lat направлению участка обзора с бпла
    int inUavsRectLat                      {0};
    //начинальная точка по Lon направлению участка обзора с бпла
    int inUavsRectLon                      {0};
    //конечная точка по Lat направлению участка обзора с бпла
    int fnUavsRectLat                      {0};
    //конечная точка по Lon направлению участка обзора с бпла
    int fnUavsRectLon                      {0};
    //абсолютная высота беспилотника над уровнем моря по точке расположения его антены
    int maxUavsAbsHRect                    {0};

    //минимальная высота рельефа по данным hgt файла
    int                                  minIntHeightData;

    //размер загруженного участка рельефа по широте
    int                                  spaceDimLat       {spaceDim};
    //размер загруженного участка рельефа по долготе
    int                                  spaceDimLon       {spaceDim};
    //минимальный радиус участка осуществления радиовидимости с беспилотника по широте
    int                                  radVisibleUavsLat   {minRadVisible};
    //минимальный радиус участка осуществления радиовидимости с беспилотника по долготе
    int                                  radVisibleUavsLon   {minRadVisible};
    //координаты местоположения антены на беспилотнике
    std::pair<int, int>                  antennaPointLatLon{0,0};
    // высота антены на беспилотнике либо относительно уровня моря, либо относительно поверхности земли.
    int                                  uavsAntennaHeight {minAntennaHeight};
    //косинус по широте
    double                               cosLat {1.0};
};

#endif // UAVSDATA_H
