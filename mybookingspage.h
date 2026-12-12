#ifndef MYBOOKINGSPAGE_H
#define MYBOOKINGSPAGE_H

#include <QWidget>

namespace Ui {
class mybookingspage;
}

class mybookingspage : public QWidget
{
    Q_OBJECT

public:
    explicit mybookingspage(QWidget *parent = nullptr);
    ~mybookingspage();

private:
    Ui::mybookingspage *ui;
};

#endif // MYBOOKINGSPAGE_H
