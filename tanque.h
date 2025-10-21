#ifndef TANQUE_H
#define TANQUE_H

#include <QMainWindow>
#include <QTimer>
#include <QDebug>
#include "QStyleFactory"

QT_BEGIN_NAMESPACE
namespace Ui {
class tanque;
}
QT_END_NAMESPACE

class tanque : public QMainWindow
{
    Q_OBJECT

public:
    tanque(QWidget *parent = nullptr);
    ~tanque();

 public slots:
    void T_principal();
    void T_1();
    void T_2();

    void displays();

    void guardar();
    void pegar();


    void cap_max_Q_max();

private:
    Ui::tanque *ui;
    QTimer timer;
};
#endif // TANQUE_H
