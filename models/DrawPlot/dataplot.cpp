#include "dataplot.h"
#include "ui_dataplot.h"
#include <QXYSeries>

#pragma execution_character_set("utf-8")

dataPlot::dataPlot(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::dataPlot)
{
    ui->setupUi(this);

    seriesMax = 0;
    seriesChkLy = new QGridLayout(ui->chkW);

    QVBoxLayout *layout = new QVBoxLayout(ui->widget);
    layout->setSpacing(2);
    layout->setMargin(2);
    xLine = new QGraphicsLineItem();
    yLine = new QGraphicsLineItem();
    cursorText = new QGraphicsTextItem();

    cview = new ChartMod();
    chart = new QChart();
    axisX = new QValueAxis;
    axisY = new QValueAxis;

    cview->setChart(chart);

    layout->addWidget(cview);

    cview->setMouseTracking(true);
    connect(cview, &ChartMod::move, this, &dataPlot::PlotMdfrMove);
    connect(cview, &ChartMod::sizeX, this, &dataPlot::PlotMdfrSizeX);
    connect(cview, &ChartMod::sizeY, this, &dataPlot::PlotMdfrSizeY);
    connect(cview, &ChartMod::cursorMove, this, &dataPlot::PlotCursor);
    connect(this, &dataPlot::cursorMoveAuto, this, &dataPlot::PlotCursorText);
    chart->legend()->hide();
    chart->scene()->addItem(xLine);
    chart->scene()->addItem(yLine);
    chart->scene()->addItem(cursorText);
    xLine->hide();
    yLine->hide();
    cursorText->hide();

    labelLayOut = new QVBoxLayout(ui->dataWidget);
    xLabel = new QLabel("pointX:");
    cLabel = new QLabel("pointY:");
    labelLayOut->addWidget(xLabel);
    labelLayOut->addWidget(cLabel);

    for(int i = 0; i < MAX_MIN_DATA_NUM*2; i++)
    {
        dataLabel[i] = new QLabel();
        dataLabel[i]->setObjectName("label"+QString::number(i+1));
        labelLayOut->addWidget(dataLabel[i]);
    }


    xLine->setVisible(true);
    yLine->setVisible(true);
    cursorText->setVisible(true);
    ui->dataWidget->setVisible(true);
}

dataPlot::~dataPlot()
{
    delete ui;

    for(int i = 0; i<MAX_SERIES_NUM; i++)
    {
        if(series[i]!=NULL)
        {
            // series[i]->deleteLater();
            delete series[i];
        }
        if(chk[i]!= NULL)
        {
            // chk[i]->deleteLater();
            delete chk[i];
        }
    }
}


void dataPlot::setLabel(QString str)
{
    ui->label->setText(str);
}


void dataPlot::seriesStatChange(void)
{
    QCheckBox* chk = (QCheckBox*)sender();
    QString name = chk->text();
    int idx = name.remove("U").remove("T").toInt()-1;

    if(chk->isChecked())
    {
        series[idx]->show();
    }
    else
    {
        series[idx]->hide();
    }
}


void dataPlot::addData(const double* data, int num)
{
    if(num > MAX_SERIES_NUM||num <= 0)
    {
        return;
    }

    //新建新增的数据线条
    if(seriesMax < num)
    {
        for(int i = 0; i < seriesMax; i++)
        {
            if(series[i]!=nullptr)
            {
                // series[i]->deleteLater();
                delete series[i];
            }
            if(chk[i]!= nullptr)
            {
                // chk[i]->deleteLater();
                delete chk[i];
            }
        }
        for(int i = 0; i<num; i++)
        {
            series[i] = new QLineSeries();
            series[i]->setName(QString::number(i+1));
            series[i]->setUseOpenGL (true);
            chart->addSeries(series[i]);
            chart->setAxisX(axisX,series[i]);
            chart->setAxisY(axisY,series[i]);

            // connect(series[i], &QLineSeries::clicked, this->cview,&ChartMod::lineNameConfirm);

            chk[i] = new QCheckBox(QString::number(i+1),ui->chkW);
            chk[i]->setStyleSheet(QString("QCheckBox{color: %1}").arg(QString(series[i]->color().name())));
            chk[i]->setCheckState(Qt::Checked);
            seriesChkLy->addWidget(chk[i], i/16, i%16, Qt::AlignCenter);
            connect(chk[i], &QCheckBox::stateChanged, this, &dataPlot::seriesStatChange);

        }
        seriesMax = num;
    }

    if(dataCacheNum > dataCacheNumMax)
    {
        dataCacheNum++;
        for(int i = 0; i<num; i++)
        {
            series[i]->remove(0);
            series[i]->append(dataCacheNum,data[i]);
            dataHandle(data[i]);
        }
    }
    else
    {
        for(int i = 0; i<num; i++)
        {
            if(series[i]->count() > dataCacheNum)
            {
                dataCacheNum = series[i]->count();//保持线条的时基一致，最大的作为最新的
            }
        }
        for(int i = 0; i<num; i++)
        {
            series[i]->append(dataCacheNum,data[i]);
            dataHandle(data[i]);
        }
    }

    autoAxis();
}

void dataPlot::addData(const uint16_t* data, int num)
{
    if(num > MAX_SERIES_NUM||num <= 0)
    {
        return;
    }

    double dataTemp[MAX_SERIES_NUM];
    for(int idx = 0; idx < num; idx++)
    {
        dataTemp[idx] = double(data[idx])/1000;
    }
    addData(dataTemp, num);
}

void dataPlot::addData(const uint32_t* data, int num)
{
    if(num > MAX_SERIES_NUM||num <= 0)
    {
        return;
    }

    double dataTemp[MAX_SERIES_NUM];
    for(int idx = 0; idx < num; idx++)
    {
        dataTemp[idx] = double(data[idx])/1000;
    }
    addData(dataTemp, num);
}

void dataPlot::addData(const int* data, int num)
{
    if(num > MAX_SERIES_NUM||num <= 0)
    {
        return;
    }

    double dataTemp[MAX_SERIES_NUM];
    for(int idx = 0; idx < num; idx++)
    {
        dataTemp[idx] = double(data[idx])/1000;
    }
    addData(dataTemp, num);
}


void dataPlot::autoAxis(void)
{
    emit cursorMoveAuto();
    if(ui->chkRoll->isChecked())
    {
        rangeXMax = dataCacheNum;
        rangeXMin = dataCacheNum - rangeXCache;
        axisX->setRange(rangeXMin, rangeXMax);
    }

    if(ui->chkFix->isChecked())
    {
        double diff = fabs(dataMax-dataMin)/10;
        double rMax,rMin;
        if(diff < fabs(dataMax) * 0.02)
        {
            rMax = dataMax + fabs(dataMax) * 0.02;
        }
        else
        {
            rMax = dataMax + diff;
        }

        if(diff < fabs(dataMax) * 0.02)
        {
            rMin = dataMin - fabs(dataMin) * 0.02;
        }
        else
        {
            rMin = dataMin - diff;
        }
        rangeYMin = rMin;
        rangeYMax = rMax;
        axisY->setRange(rangeYMin, rangeYMax);
    }






}




//鼠标事件--------------------------------

void ChartMod::mousePressEvent(QMouseEvent *event)
{
    if(!this->underMouse())
    {
        return;
    }
    if(event->buttons() & Qt::LeftButton)
    {
        lastPos = new QPoint(event->pos());
    }

}

void ChartMod::mouseReleaseEvent(QMouseEvent *event)
{
    Q_UNUSED(event);
    lastPos = nullptr;
}

void ChartMod::mouseMoveEvent(QMouseEvent *event)
{
    if(!this->underMouse())
    {
        return;
    }

    cursorCache.setX(event->pos().x());
    cursorCache.setY(event->pos().y());
    emit cursorMove(event->pos().x(),event->pos().y());

    if((event->buttons() & Qt::LeftButton)&&(lastPos!=nullptr))
    {
        int deltaX = event->pos().x() - lastPos->x();
        int deltaY = event->pos().y() - lastPos->y();
        lastPos->setX(event->pos().x());
        lastPos->setY(event->pos().y());
        emit move(deltaX,deltaY);


    }
}

void ChartMod::wheelEvent(QWheelEvent *event)
{
    if(!this->underMouse())
    {
        return;
    }

    int del = event->delta();
    if(event->modifiers() == Qt::ControlModifier)
    {
        emit sizeY(del);
    }
    else
    {
        emit sizeX(del);
    }

}

void dataPlot::PlotMdfrMove(int x, int y)
{
    if(cview->width() == 0) return;

    double rangePerPixX = (rangeXMax-rangeXMin)/cview->width();
    rangeXMin -= x*rangePerPixX;
    rangeXMax -= x*rangePerPixX;
    axisX->setRange(rangeXMin, rangeXMax);


    double rangePerPixY = (rangeYMax-rangeYMin)/cview->height();
    rangeYMin += y*rangePerPixY;
    rangeYMax += y*rangePerPixY;
    axisY->setRange(rangeYMin, rangeYMax);
}

void dataPlot::PlotMdfrSizeX(int n)
{
    double rate = double(n)/1200;

    double mid = (rangeXMax + rangeXMin)/2;

    rangeXMin = (rangeXMin-mid)*(1-rate)+mid;
    rangeXMax = (rangeXMax-mid)*(1-rate)+mid;
    axisX->setRange(rangeXMin, rangeXMax);

    rangeXCache = rangeXMax - rangeXMin;

}

void dataPlot::PlotMdfrSizeY(int n)
{
    double rate = double(n)/1200;

    double mid = (rangeYMax + rangeYMin)/2;

    rangeYMin = (rangeYMin-mid)*(1-rate)+mid;
    rangeYMax = (rangeYMax-mid)*(1-rate)+mid;

    axisY->setRange(rangeYMin, rangeYMax);
}

void dataPlot::PlotCursor(int curX, int curY)
{
    if(!ui->chkCursor->isChecked())
    {
        return;
    }
    QPointF plotP =  chart->mapToValue(QPoint(curX,curY));
    xLine->setLine(curX,0,curX,this->height());
    yLine->setLine(0,curY,this->width(),curY);
    QString text = tr(" 点:  ")+QString::number(int(plotP.x()),10)+ "\n" + tr(" 值:  ")+QString::number(plotP.y(),'g',5);
    cursorText->setPlainText(text);
    cursorText->setPos(QPoint(curX+15,curY+15));
    // ui->chkCursor->setText(tr("光标") + text);

    cursorDataLoad(plotP);
}

void dataPlot::PlotCursorText()
{
    if(!ui->chkCursor->isChecked())
    {
        return;
    }
    QPointF plotP =  chart->mapToValue(cview->cursorCache);
    int curX = cview->cursorCache.x();
    int curY = cview->cursorCache.y();
    QString text = tr(" 点:  ")+QString::number(int(plotP.x()),10)+ "\n" + tr(" 值:  ")+QString::number(plotP.y(),'g',5);
    cursorText->setPlainText(text);
    cursorText->setPos(QPoint(curX+15,curY+15));
    // ui->chkCursor->setText(tr("光标") + text);

    cursorDataLoad(plotP);
}

static bool ifAlreadyRecord(int* data, int dataNum, int value)
{
    for(int i = 0; i < dataNum; i++)
    {
        if(data[i] == value)
        {
            return true;
        }
    }
    return false;
}

void dataPlot::cursorDataLoad(QPointF p)
{
    int x = int(p.x());
    double y = p.y();


    if(x >= rangeXMin && x <= rangeXMax)
    {
        xLabel->setText("pointX:" + QString::number(x,10));
    }

    if(y >= rangeYMin && y <= rangeYMax)
    {
        cLabel->setText("pointY:" + QString::number(y,'g',5));
    }

    int seriesIdxSort[MAX_MIN_DATA_NUM*2];

    for(int i = 0,j = MAX_MIN_DATA_NUM*2-1; i < MAX_MIN_DATA_NUM; i++,j--)
    {
        seriesIdxSort[i] = -1;
        seriesIdxSort[j] = -1;
        double maxValue = -999999999999,minValue = 9999999999999;

        for(int idx = 0; idx < seriesMax; idx++)
        {
            if(x >= rangeXMin && x <= rangeXMax
                && x >= 1 && x < series[idx]->count())
            {
                if(ifAlreadyRecord(seriesIdxSort,MAX_MIN_DATA_NUM*2,idx))
                {
                    continue;
                }
                if(series[idx]->at(x).y() > maxValue)
                {
                    maxValue = series[idx]->at(x).y();
                    seriesIdxSort[i] = idx;
                }
                else if(series[idx]->at(x).y() < minValue)
                {
                    minValue = series[idx]->at(x).y();
                    seriesIdxSort[j] = idx;
                }
            }
        }

    }


    for(int i = 0,j = MAX_MIN_DATA_NUM*2-1; i < MAX_MIN_DATA_NUM; i++,j--)
    {
        int MaxIdx = seriesIdxSort[i];
        int MinIdx = seriesIdxSort[j];

        if(dataLabel[i] != nullptr && dataLabel[j] != nullptr)
        {
            if(MaxIdx != -1)
            {
                dataLabel[i]->setText(QString::number(MaxIdx+1) + ": "
                                      + QString::number(series[MaxIdx]->at(x).y(),'f',3)
                                      + QString("-max%1").arg(i+1));
                dataLabel[i]->setStyleSheet(QString("QLabel{color: %1}").arg(QString(series[MaxIdx]->color().name())));
            }
            else
            {
                dataLabel[i]->setText("");
            }

            if(MinIdx != -1)
            {
                dataLabel[j]->setText(QString::number(MinIdx+1)
                                      + ": " + QString::number(series[MinIdx]->at(x).y(),'f',3)
                                      + QString("-min%1").arg(i+1));
                dataLabel[j]->setStyleSheet(QString("QLabel{color: %1}").arg(QString(series[MinIdx]->color().name())));
            }
            else
            {
                dataLabel[j]->setText("");
            }
        }
    }
}




void dataPlot::clearAllData()
{
    for(int i = 0; i < MAX_SERIES_NUM; i++)
    {
        if(series[i] != NULL)
        {
            series[i]->clear();
        }
    }
    dataCacheNum = 0;
    dataMax = -999999999;
    dataMin = 999999999;
    autoAxis();
}


void dataPlot::on_chkSelAll_stateChanged(int arg1)
{
    Q_UNUSED(arg1);
    bool b = ui->chkSelAll->isChecked();
    for(int i = 0; i<MAX_SERIES_NUM; i++)
    {
        if(chk[i]!=nullptr)
        {
            chk[i]->setChecked(b);
        }
    }
}


void dataPlot::on_chkCursor_stateChanged(int arg1)
{
    Q_UNUSED(arg1);
    if(!ui->chkCursor->isChecked())
    {
        xLine->setVisible(false);
        yLine->setVisible(false);
        cursorText->setVisible(false);
        ui->chkCursor->setText(tr("光标"));
        ui->dataWidget->setVisible(false);
        return;
    }
    else
    {
        xLine->setVisible(true);
        yLine->setVisible(true);
        cursorText->setVisible(true);
        ui->dataWidget->setVisible(true);
    }
}


void dataPlot::on_clearAll_clicked()
{
    clearAllData();
}


void dataPlot::resizeEvent(QResizeEvent *event)
{
    if(this->width()<430)
    {
        ui->dataWidget->hide();
    }
    else
    {
        ui->dataWidget->show();
    }
}
