#ifndef transformation_H
#define transformation_H

#define minInt16 -32768
#define maxInt16  32767

//пространственная градация по градусу по обоим направлениям
#define spaceDim         1201

//минимальный размер радиуса области видимости по градусу из точки расположения антены в градациях
#define minRadVisible    25

//максимальный размер радиуса области видимости из точки расположения антены на БПЛА по широте
#define maxRadLatVisible   300
//максимальный размер радиуса области видимости из точки расположения антены на БПЛА по долготе
#define maxRadLonVisible   250

//минимальная заданная высота антены БПЛА над уровнем моря или земли
#define minAntennaHeight 10
//макимальная заданная высота антены БПЛА над уровнем моря или земли
#define maxAntennaHeight 200

//полный размер градуса по широте в километрах
#define dimDegKm         111.3
#define mathPi           3.1415926

//размер расширения точки нахождения беспилотника (для наглядности)
#define radPointUavs   3
//число делений по долготе (связано с текстурой)
#define NLon           10
//число делений по широте (связано с текстурой)
#define NLat           10

//эта функция и представляет собой алгоритм расчета области радиовидимости (он не самый медленный рекурсионно-итерационный)
inline void createMaskData(
    int fullWidth, int inLat, int inLon, int fnLat, int fnLon, std::vector<std::pair<int, int>> vectorPoints, int maxAbsHeight, int maskCell,
    const std::vector<int>& vectorData,  std::vector<int>& vectorMask
)
{
    int uavsRectWidth  = fnLat - inLat + 1;
    std::vector<std::pair<int, int>> newVectorPoints;
    newVectorPoints.resize(0);

    //перебираем последние краевые точки создаваемой области радиовидимости с беспилотника
    for (int count = 0; count <vectorPoints.size(); count++)
    {
        int fixLat = vectorPoints[count].first;
        int fixLon = vectorPoints[count].second;
        for (int i=-1; i<=1; i++)
        {
            for (int j=-1; j<=1; j++)
            {
                if ( (fixLat+i >= inLat) && (fixLat+i <= fnLat) && (fixLon+j >= inLon) && (fixLon+j <= fnLon))
                {
                    if (vectorData[fullWidth*(fixLon+j) + fixLat+i] <= maxAbsHeight && vectorMask[uavsRectWidth*(fixLon+j-inLon)+(fixLat+i-inLat)] == 0)
                    {
                        //помечаем точку радиовидимости
                        vectorMask[uavsRectWidth*(fixLon+j-inLon)+(fixLat+i-inLat)] = maskCell;
                        //собрали новый набор точек радиовидимости
                        newVectorPoints.push_back({fixLat+i, fixLon+j});
                    }
                }
            }
        }
    }

    //переходим к следующей итерации пометки точек области радиовидимости
    if (newVectorPoints.size() > 0) createMaskData(fullWidth, inLat, inLon, fnLat, fnLon, newVectorPoints, maxAbsHeight, maskCell, vectorData, vectorMask);
}

#endif // transformation_H
