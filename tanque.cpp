#include "tanque.h"
#include "ui_tanque.h"

tanque::tanque(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::tanque)
{
    ui->setupUi(this);
    QApplication::setStyle(QStyleFactory::create("Fusion"));
    //tanque 1
    connect(ui->dial_TP_salida,SIGNAL(sliderReleased()),this,SLOT(T_1()));
    connect(ui->dial_tanque1,SIGNAL(sliderReleased()),this,SLOT(T_1()));
    connect(ui->bloqueo_T1,SIGNAL(),this,SLOT(T_1()));
    connect(ui->tanque1,SIGNAL(sliderReleased()),this,SLOT(T_1()));
    connect(ui->tanque2,SIGNAL(sliderReleased()),this,SLOT(T_1()));

    //tanque 2
    connect(ui->dial_TP_salida,SIGNAL(sliderReleased()),this,SLOT(T_2()));
    connect(ui->dial_tanque2,SIGNAL(sliderReleased()),this,SLOT(T_2()));
    connect(ui->bloqueo_T1,SIGNAL(),this,SLOT(T_2()));

    //displays
    connect(ui->dial_TP_entrada,SIGNAL(sliderReleased()),this,SLOT(displays()));
    connect(ui->dial_TP_salida,SIGNAL(sliderReleased()),this,SLOT(displays()));
    connect(ui->dial_tanque1,SIGNAL(sliderReleased()),this,SLOT(displays()));
    connect(ui->dial_tanque2,SIGNAL(sliderReleased()),this,SLOT(displays()));

    //cap y max
    connect(ui->dial_TP_entrada,SIGNAL(sliderReleased()),this,SLOT(cap_max_Q_max()));
    connect(ui->dial_TP_salida,SIGNAL(sliderReleased()),this,SLOT(cap_max_Q_max()));
    connect(ui->dial_tanque1,SIGNAL(sliderReleased()),this,SLOT(cap_max_Q_max()));
    connect(ui->dial_tanque2,SIGNAL(sliderReleased()),this,SLOT(cap_max_Q_max()));
    connect(ui->incio_simulation,SIGNAL(),this,SLOT(cap_max_Q_max()));
    connect(ui->actionguardar,SIGNAL(triggered()), this, SLOT(guardar()));
    connect(ui->actionpegar,SIGNAL(triggered()), this, SLOT(pegar()));



    connect(&timer,SIGNAL(timeout()),this,SLOT (T_principal()));
    connect(&timer,SIGNAL(timeout()),this,SLOT (T_1()));
    connect(&timer,SIGNAL(timeout()),this,SLOT (T_2()));
    connect(&timer,SIGNAL(timeout()),this,SLOT (cap_max_Q_max()));
    connect(&timer,SIGNAL(timeout()),this,SLOT (displays()));
    timer.start(1000);
    ui->lineEdit->setReadOnly(true);
    ui->lineEdit_2->setReadOnly(true);
    ui->lineEdit_3->setReadOnly(true);
    ui->lineEdit_4->setReadOnly(true);
    ui->lineEdit_5->setReadOnly(true);
    ui->lineEdit_6->setReadOnly(true);
    ui->lineEdit_7->setReadOnly(true);
    ui->lineEdit_8->setReadOnly(true);

}

tanque::~tanque()
{
    delete ui;
}

void tanque::T_principal()
{
    ui->tanque_principal->setMaximum(ui->TP_max->value());
    if(ui->tanque_principal->value()< ui->TP_max->value()){
        double RED_value= (ui->dial_TP_entrada->value()/3600.0)-(ui->dial_TP_salida->value()/3600.0);
        qDebug() << RED_value;
        double level_tank= ui->tanque_principal->value();
        if(ui->dial_TP_entrada->value()!=0)
        ui->errorTP->setText("llenando");
        else{
            ui->errorTP->setText("stop");
        }

        ui->tanque_principal->setValue((level_tank + RED_value));
    }

        if((ui->tanque_principal->value()+(ui->dial_TP_entrada->value()/3600.0))> ui->TP_max->value()){
        ui->errorTP->setText("tanque en su max capacidad");
        ui->dial_TP_entrada->setValue(0);
        ui->dial_TP_entrada->setEnabled(false);
        }
        if((ui->tanque_principal->value()-(ui->dial_TP_salida->value()/3600.0))<(ui->TP_max->value()*0.1)||(ui->tanque1->value()> ui->T1_max->value() && ui->tanque2->value()> ui->T2_max->value() )){
        ui->errorTP->setText("tanque < 10%");
        ui->dial_TP_salida->setValue(0);
        ui->dial_TP_salida->setEnabled(false);
        }
        if(ui->bloqueo_T1->isChecked()==true && ui->bloqueo_T2->isChecked()==true){
        ui->dial_TP_salida->setValue(0);
        }
        if(ui->valvule_T1->value()==0 && (ui->valvule_T1->value()/3600.0)==0 && ui->tanque1->value()>(ui->T1_max->value()*0.8) && ui->tanque2->value()>(ui->T1_max->value()*0.8)){
            ui->dial_TP_salida->setValue(0);
        }
}

void tanque::T_1()
{
    ui->tanque1->setMaximum(ui->T1_max->value());
    ui->valvule_T1->setEnabled(false);

    //caso que llega a su maxima capacidad
    if((ui->tanque1->value()+ui->valvule_T1->value())> ui->T1_max->value()){
        ui->errorT1->setText("tanque en su max capacidad");
        ui->valvule_T1->setValue(0);
        ui->valvule_T1->isEnabled();
    }
    else{ //en caso que no este en su maxima capacidad que regule cuanto entra a
          //la valvula segun si esta o no bloqueado el tanque
        if(ui->bloqueo_T2->isChecked()==false)
            ui->valvule_T1->setValue(((ui->dial_TP_salida)->value()/3600)/2);
        else{
            ui->valvule_T1->setValue((ui->dial_TP_salida->value()/3600.0));
        }
    }

    //este es el llenado del tanque
    if( ( ui->tanque1->value()< ui->T1_max->value() )  && ui->bloqueo_T1->isChecked()==false){
        double RED_value= (ui->valvule_T1->value()-(ui->dial_tanque1->value()/3600.0));

        if(ui->tanque1->value()>(ui->T1_max->value()*0.1))
            RED_value= RED_value+(-ui->dial_tanque1->value()/3600.0);

        double level_tank= ui->tanque1->value();
        if(ui->valvule_T2->value()!=0)
        ui->errorT1->setText("llenando");
        ui->tanque1->setValue((level_tank + RED_value));
    }


    if((ui->tanque1->value()-ui->valvule_T1->value())<(ui->T1_max->value()*0.1)){
        ui->errorT1->setText("tanque < 10%");
        ui->dial_tanque1->setValue(0);
    }
}

void tanque::T_2()
{
    ui->tanque2->setMaximum(ui->T2_max->value());
    ui->valvule_T2->setEnabled(false);
    if((ui->tanque2->value()+ui->valvule_T2->value())> ui->T2_max->value()){
        ui->errorT2->setText("tanque en su max capacidad");
        ui->valvule_T2->setValue(0);
        ui->valvule_T2->isEnabled();
    }
    else{
        if(ui->bloqueo_T1->isChecked()==false)
            ui->valvule_T2->setValue((ui->dial_TP_salida->value()/3600.0)/2);
        else{
            ui->valvule_T2->setValue((ui->dial_TP_salida->value()/3600.0));
        }
    }
    if(ui->tanque2->value()< ui->T2_max->value() && ui->bloqueo_T2->isChecked()==false){
        double RED_value= (ui->valvule_T2->value()-(ui->dial_tanque2->value()/3600.0));
        double level_tank= ui->tanque2->value();
        if(ui->valvule_T2->value()!=0)
        ui->errorT2->setText("llenando");
        else{
        ui->errorT2->setText("stop");
        }

        ui->tanque2->setValue((level_tank + RED_value));
    }

    if((ui->tanque2->value()-ui->valvule_T2->value())<(ui->T2_max->value()*0.1)){
        ui->errorT2->setText("tanque < 10%");
        ui->dial_tanque2->setValue(0);
    }
}

void tanque::displays()
{
    ui->lcd_red->display(ui->dial_TP_entrada->value());
    ui->lcd_salida_TP->display(ui->dial_TP_salida->value());
    ui->lcd_tanque1_salida->display(ui->dial_tanque1->value());
    ui->lcd_tanque2_salida->display(ui->dial_tanque2->value());
}

void tanque::guardar()
{
    if(ui->actionguardar->isEnabled()){
    struct lectura{
        int dial_TP_entrada,dial_T1_salida,dial_T2_salida,dial_TP_salida;
        double level_TP, level_T1, level_T2;
        int TP_max,T1_max,T2_max;
        bool bloqueo_T1,bloqueo_T2;
    } *n;
    n=(struct lectura*) malloc(sizeof(struct lectura));
    n->dial_TP_entrada=ui->dial_TP_entrada->value();
    n->dial_TP_salida=ui->dial_TP_salida->value();
    n->dial_T1_salida=ui->dial_tanque1->value();
    n->dial_T2_salida=ui->dial_tanque2->value();
    n->level_TP=ui->tanque_principal->value();
    n->level_T1=ui->tanque1->value();
    n->level_T2=ui->tanque2->value();
    n->TP_max=ui->TP_max->value();
    n->T1_max=ui->T1_max->value();
    n->T2_max=ui->T2_max->value();
    n->bloqueo_T1=ui->bloqueo_T1->isEnabled();
    n->bloqueo_T2=ui->bloqueo_T2->isEnabled();
    FILE *a=fopen("tanques.dat","wb");
    int r=fwrite(n,sizeof(struct lectura),1,a);
    if (r!=1){
        qDebug() << "error en guardado de tanque";
    }


    fclose(a);
    free(n);
    }
}

void tanque::pegar()
{
    if(ui->actionpegar->isEnabled()){
    struct lectura{
        int dial_TP_entrada,dial_T1_salida,dial_T2_salida,dial_TP_salida;
        double level_TP, level_T1, level_T2;
        int TP_max,T1_max,T2_max;
        bool bloqueo_T1,bloqueo_T2;
    } *n;
    n=(struct lectura*) malloc(sizeof(struct lectura));
    FILE *a=fopen("tanques.dat","rb");
    int r=fread(n,sizeof(struct lectura),1,a);
    if (r!=1){
        qDebug() << "error en pegado de tanque";
    }
    ui->dial_TP_entrada->setValue(n->dial_TP_entrada);
    ui->dial_TP_salida->setValue(n->dial_TP_salida);
    ui->dial_tanque1->setValue(n->dial_T1_salida);
    ui->dial_tanque2->setValue(n->dial_T2_salida);
    ui->tanque_principal->setValue(n->level_TP);
    ui->tanque1->setValue(n->level_T1);
    ui->tanque2->setValue(n->level_T2);
    ui->TP_max->setValue(n->TP_max);
    ui->T1_max->setValue(n->T1_max);
    ui->T2_max->setValue(n->T2_max);
    ui->bloqueo_T1->setEnabled(n->bloqueo_T1);
    ui->bloqueo_T2->setEnabled(n->bloqueo_T2);

    fclose(a);
    free(n);
    }
}




void tanque::cap_max_Q_max()
{
    if(ui->incio_simulation->isChecked()){
        ui->entrada_TP_max->setReadOnly(true);
        ui->salida_TP_max->setReadOnly(true);
        ui->salida_T1_max->setReadOnly(true);
        ui->salida_T2_max->setReadOnly(true);
        ui->TP_max->setReadOnly(true);
        ui->T1_max->setReadOnly(true);
        ui->T2_max->setReadOnly(true);

        ui->dial_TP_entrada->setEnabled(true);
        ui->dial_TP_salida->setEnabled(true);
        ui->dial_tanque1->setEnabled(true);
        ui->dial_tanque2->setEnabled(true);


        ui->dial_TP_entrada->setMaximum(ui->entrada_TP_max->value());
        ui->dial_TP_salida->setMaximum(ui->salida_TP_max->value());
        ui->dial_tanque1->setMaximum(ui->salida_T1_max->value());
        ui->dial_tanque2->setMaximum(ui->salida_T2_max->value());
    }
    else{
        ui->entrada_TP_max->setReadOnly(false);
        ui->salida_TP_max->setReadOnly(false);
        ui->salida_T1_max->setReadOnly(false);
        ui->salida_T2_max->setReadOnly(false);
        ui->TP_max->setReadOnly(false);
        ui->T1_max->setReadOnly(false);
        ui->T2_max->setReadOnly(false);

        ui->dial_TP_entrada->setValue(0);
        ui->dial_TP_salida->setValue(0);
        ui->dial_tanque1->setValue(0);
        ui->dial_tanque2->setValue(0);

        ui->dial_TP_entrada->setEnabled(false);
        ui->dial_TP_salida->setEnabled(false);
        ui->dial_tanque1->setEnabled(false);
        ui->dial_tanque2->setEnabled(false);
    }
}


/*
void tanque::T_1()
{
    ui->tanque1->setMaximum(ui->T1_max->value());
    ui->valvule_T1->setEnabled(false);

    //caso que llega a su maxima capacidad
    if((ui->tanque1->value()+ui->valvule_T1->value())> ui->T1_max->value()){
        ui->errorT1->setText("tanque en su max capacidad");
        ui->tanque1->setValue(ui->T1_max->value());
    }
    else{ //en caso que no este en su maxima capacidad que regule cuanto entra a
          //la valvula segun si esta o no bloqueado el tanque
        if(ui->bloqueo_T2->isChecked()==false)
            ui->valvule_T1->setValue(ui->dial_TP_salida->value()/2);
        else{
            ui->valvule_T1->setValue(ui->dial_TP_salida->value());
        }
    }

    //este es el llenado del tanque
    if((ui->tanque1->value()< ui->T1_max->value() || ui->tanque1) && ui->bloqueo_T1->isChecked()==false){
        double RED_value= (ui->valvule_T1->value()-ui->dial_tanque1->value());
        double level_tank= ui->tanque1->value();
        if(ui->valvule_T2->value()!=0)
        ui->errorT1->setText("llenando");
        else{
            ui->errorT1->setText("stop");
        }
        ui->tanque1->setValue((level_tank + RED_value));
    }


    if((ui->tanque1->value()-ui->valvule_T1->value())<(ui->T1_max->value()*0.1)){
        ui->errorT1->setText("tanque < 10%");
        ui->dial_tanque1->setValue(0);
    }
}
*/

