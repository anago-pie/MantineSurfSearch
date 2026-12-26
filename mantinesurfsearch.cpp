#include "mantinesurfsearch.h"
#include "ui_mantinesurfsearch.h"
#include "calculate.h"
#include <QtConcurrent>
#include <QFutureWatcher>

Calculate calc;

MantineSurfSearch::MantineSurfSearch(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MantineSurfSearch)
{
    ui->setupUi(this);
    CourseInfo::setup_course_info();
}

MantineSurfSearch::~MantineSurfSearch()
{
    delete ui;
}

void insert_wave(QTableWidget* table, WaveInfo* wave_info, Course course, int frame, int row=-1){
    if(row==-1){
        row= table -> rowCount();
    }
    table -> insertRow(row);
    
    table -> setItem(row, 0, new QTableWidgetItem(QString::number(frame)));
    CourseInfoNode* ci = &CourseInfo::course_info[course];
    int all_limit = (ci->low_base_length + ci->high_base_length +450 + 300 + 30) * (ci->low_high_wave_count/2) + 150;
    int all_length=225*(ci->low_high_wave_count-1)+150;

    for(int i=0;i<8;i++){
        if(i>=wave_info->wave.size()){
            table -> setItem(row, 2+i, new QTableWidgetItem("-"));
        }
        else{
            if(i%2==0){
                // low
                int length = ci->low_base_length + 300 - wave_info->wave[i].second;
                all_length += length;
                string str = to_string(length) + "(" + to_string(-int(wave_info->wave[i].second)) +")";

                table -> setItem(row, 2+i, new QTableWidgetItem(QString::fromStdString(str)));
            }
            else{
                // high
                int length = ci->high_base_length + 30 - wave_info->wave[i].second;
                all_length += length;
                string str = to_string(length) + "(" + to_string(-int(wave_info->wave[i].second)) +")";

                table -> setItem(row, 2+i, new QTableWidgetItem(QString::fromStdString(str)));
            }
        }
    }

    {
        string str=to_string(all_length) + "(" + to_string(-int(all_limit-all_length))+")";

        table -> setItem(row, 1, new QTableWidgetItem(QString::fromStdString(str)));
    }
}

void MantineSurfSearch::on_calculateButton_clicked(){
    QLabel* textArea = ui -> searchResultText;
    textArea -> setText("探索中...");
    QPushButton* calc_button = ui -> calculateButton;
    calc_button -> setEnabled(false);

    uint32_t seed = stoul(ui -> initialSeedInput -> text().toStdString(), nullptr, 16);
    int search_width = stoi(ui -> searchWidthInput -> text().toStdString(), nullptr, 10);

    uint64_t low_tolerance = stoul(ui -> lowWaveLossToleranceInput -> text().toStdString(), nullptr, 10);
    uint64_t high_tolerance = stoul(ui -> highWaveLossToleranceInput -> text().toStdString(), nullptr, 10);
    uint64_t all_tolerance = stoul(ui -> allLossToleranceInput -> text().toStdString(), nullptr, 10);

    QTableWidget* result_table = ui -> searchResultTable;

    Course course;
    if(ui -> noramalRadioButton -> isChecked()){
        course=Course::Normal;
    }
    else if(ui-> superRadioButton -> isChecked()){
        course = Course::Super;
    }
    else if(ui -> hyperRadioButton -> isChecked()){
        course = Course::Hyper;
    }
    else if(ui -> masterRadioButton -> isChecked()){
        course = Course::Master;
    }

    QtConcurrent::run([seed, search_width, course](){
        calc.set_initial_seed(seed, search_width);
        calc.calculate_waves(course, search_width);
    }).then(this, [result_table,search_width,low_tolerance,high_tolerance,all_tolerance,textArea,course,calc_button](){
        result_table -> clearContents();
        result_table -> setRowCount(0);
        if(search_width==0){
            return;
        }
        for(int i=0;i<search_width;i++){
            bool ok=true;
            int loss_sum=0;
            WaveInfo* wi = calc.get_wave_info(i);
            for(int j=0;j<wi->wave.size();j++){
                loss_sum+=wi->wave[j].second;
                if(j%2==0){
                    if(wi -> wave[j].second > low_tolerance) ok=false;
                }
                else{
                    if(wi -> wave[j].second > high_tolerance) ok=false;
                }
            }        
            if(loss_sum>all_tolerance) ok=false;

            if(ok){
                insert_wave(result_table, wi, course, i);
            }
        }
        int count = result_table -> rowCount();
        textArea -> setText(QString::fromStdString(to_string(count)+"件 見つかりました"));
        calc_button -> setEnabled(true);
    });

    return;
}

void MantineSurfSearch::on_searchResultTable_itemClicked(){
    QTableWidget* search_table = ui -> searchResultTable;
    QTableWidget* nearby_table = ui -> neaebyResultTable;
    int nearby_width = stoi(ui -> displayNearbyResultCountInput ->text().toStdString());

    nearby_table -> clearContents();
    nearby_table -> setRowCount(0);

    int frame = stoi(search_table -> item(search_table -> currentRow(), 0) -> text().toStdString());

    int target_row;

    for(int i=-nearby_width;i<=nearby_width;i++){
        if(i+frame<0 || i+frame>calc.get_current_search_width()) continue;
        insert_wave(nearby_table, calc.get_wave_info(frame+i), calc.course,i,-1);
        if(i==0){
            target_row = nearby_table -> rowCount()-1;
        }
    }

    for(int i=0;i<10;i++){
        nearby_table->item(target_row, i) -> setBackground(QBrush(QColor(255,215,215)));
    }

    QTimer::singleShot(0, this,[nearby_table, nearby_width, target_row](){
        nearby_table -> scrollToItem(nearby_table->item(target_row, 0), QAbstractItemView::PositionAtCenter);
    });
}