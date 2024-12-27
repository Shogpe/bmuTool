#ifndef DATAPLOT_H
#define DATAPLOT_H

#include <QWidget>
#include <QtCharts>
#include <QChartView>
#include <QLineSeries>
#include <QValueAxis>

#define MAX_SERIES_NUM          64
#define DATE_MAX_NUM_DEFAULT   50000
#define MAX_MIN_DATA_NUM       5

//----------------------------------------------------------------------------------------------
//Chart Class
//----------------------------------------------------------------------------------------------
class ChartMod : public QChartView
{
 Q_OBJECT
public:
//    ChartMod(QWidget* pParent = nullptr);
//    ~ChartMod();
    QPoint cursorCache = QPoint(0,0);
protected:
    virtual void mouseMoveEvent(QMouseEvent *event) override;
    virtual void mousePressEvent(QMouseEvent *event) override;
    virtual void mouseReleaseEvent(QMouseEvent *event) override;
    virtual void wheelEvent(QWheelEvent *event) override;
private:
    bool m_bMiddleButtonPressed;
    QPoint* lastPos;

signals:
    void move(int x,int y);
    void sizeX(int n);
    void sizeY(int n);
    void cursorMove(int curX, int curY);

};





//----------------------------------------------------------------------------------------------
//Plot Class
//----------------------------------------------------------------------------------------------
namespace Ui {
class dataPlot;
}

class dataPlot : public QWidget
{
    Q_OBJECT

public:
    explicit dataPlot(QWidget *parent = nullptr);
    ~dataPlot();




private:
    Ui::dataPlot *ui;


public:
    void setLabel(QString str);
    void addData(const double* data, int num);    //1:1
    void addData(const uint16_t* data, int num);  //1:1000
    void addData(const uint32_t* data, int num);  //1:1000
    void addData(const int* data, int num);       //1:1000

    void setDataCacheNumMax(int len){ if(len>1) dataCacheNumMax = len;}//最多缓存点数
    int getDataCacheNumMax(void){ return dataCacheNumMax;}//最多缓存点数

    int getDataCacheNum(void){ return dataCacheNum;}//当前缓存点数

    void clearAllData();


public:




private:
    void PlotMdfrMove(int x,int y);
    void PlotMdfrSizeX(int n);
    void PlotMdfrSizeY(int n);
    void PlotCursor(int curX, int curY);
    void PlotCursorText();
    void cursorDataLoad(QPointF p);

    int seriesMax;

    ChartMod*    cview;
    QChart*      chart;
    QValueAxis*  axisX;
    QValueAxis*  axisY;
    QLineSeries* series[MAX_SERIES_NUM]{NULL};
    QCheckBox*   chk[MAX_SERIES_NUM]{NULL};
    QGridLayout* seriesChkLy;

    double rangeXCache = 500;
    double rangeXMin;
    double rangeXMax;
    double rangeYMin;
    double rangeYMax;
    double dataMax = -999999999;
    double dataMin = 999999999;
    void dataHandle(const double d)
    {
        if(d > dataMax) dataMax = d;
        if(d < dataMin) dataMin = d;
    }

    int dataCacheNumMax = DATE_MAX_NUM_DEFAULT;
    int dataCacheNum    = 0;

    QGraphicsLineItem* xLine;
    QGraphicsLineItem* yLine;
    QGraphicsTextItem* cursorText;

    QVBoxLayout* labelLayOut = nullptr;
    QLabel* dataLabel[MAX_MIN_DATA_NUM*2] = {nullptr};
    QLabel* xLabel = nullptr;
    QLabel* cLabel = nullptr;

    void autoAxis(void);
    void seriesStatChange(void);

signals:
    void finishedPlot(int idx);
    void cursorMoveAuto();

private slots:
    void on_chkSelAll_stateChanged(int arg1);
    void on_chkCursor_stateChanged(int arg1);
    void on_clearAll_clicked();

protected:
    void resizeEvent(QResizeEvent *event);
};

#endif // DATAPLOT_H
