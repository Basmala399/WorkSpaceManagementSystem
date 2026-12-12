#include "mybookingspage.h"
#include "ui_mybookingspage.h"

mybookingspage::mybookingspage(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::mybookingspage)
{
    ui->setupUi(this);
}

mybookingspage::~mybookingspage()
{
    delete ui;
}
