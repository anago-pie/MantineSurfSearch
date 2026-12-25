#ifndef MANTINESURFSEARCH_H
#define MANTINESURFSEARCH_H

#include <QMainWindow>
#include <QFutureWatcher>

namespace Ui {
class MantineSurfSearch;
}

class MantineSurfSearch : public QMainWindow
{
    Q_OBJECT

public:
    explicit MantineSurfSearch(QWidget *parent = nullptr);
    ~MantineSurfSearch();

private:
    Ui::MantineSurfSearch *ui;

private slots:
    void on_calculateButton_clicked();
    void on_searchResultTable_itemClicked();
};

#endif // MANTINESURFSEARCH_H
