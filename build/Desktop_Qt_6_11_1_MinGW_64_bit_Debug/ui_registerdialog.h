/********************************************************************************
** Form generated from reading UI file 'registerdialog.ui'
**
** Created by: Qt User Interface Compiler version 6.11.1
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_REGISTERDIALOG_H
#define UI_REGISTERDIALOG_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QDialog>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_registerDialog
{
public:
    QVBoxLayout *verticalLayout_2;
    QVBoxLayout *verticalLayout;
    QSpacerItem *verticalSpacer;
    QWidget *widget;
    QHBoxLayout *horizontalLayout_7;
    QLabel *err_tip;
    QHBoxLayout *horizontalLayout_5;
    QLabel *user_label;
    QLineEdit *user_Edit;
    QHBoxLayout *horizontalLayout_4;
    QLabel *email_label;
    QLineEdit *email_edit;
    QHBoxLayout *horizontalLayout_3;
    QLabel *pass_label;
    QLineEdit *pass_Edit;
    QHBoxLayout *horizontalLayout_2;
    QLabel *confirm_label;
    QLineEdit *confirm_Edit;
    QHBoxLayout *horizontalLayout;
    QLabel *varify_label;
    QLineEdit *varify_Edit;
    QPushButton *get_code;
    QSpacerItem *verticalSpacer_2;
    QHBoxLayout *horizontalLayout_6;
    QSpacerItem *horizontalSpacer;
    QPushButton *confirm_btn;
    QPushButton *cancel_btn;
    QSpacerItem *horizontalSpacer_2;
    QSpacerItem *verticalSpacer_3;

    void setupUi(QDialog *registerDialog)
    {
        if (registerDialog->objectName().isEmpty())
            registerDialog->setObjectName("registerDialog");
        registerDialog->resize(300, 500);
        registerDialog->setMinimumSize(QSize(300, 500));
        registerDialog->setMaximumSize(QSize(300, 500));
        verticalLayout_2 = new QVBoxLayout(registerDialog);
        verticalLayout_2->setObjectName("verticalLayout_2");
        verticalLayout = new QVBoxLayout();
        verticalLayout->setObjectName("verticalLayout");
        verticalSpacer = new QSpacerItem(20, 40, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Expanding);

        verticalLayout->addItem(verticalSpacer);

        widget = new QWidget(registerDialog);
        widget->setObjectName("widget");
        widget->setMinimumSize(QSize(0, 20));
        horizontalLayout_7 = new QHBoxLayout(widget);
        horizontalLayout_7->setObjectName("horizontalLayout_7");
        err_tip = new QLabel(widget);
        err_tip->setObjectName("err_tip");
        err_tip->setAlignment(Qt::AlignmentFlag::AlignCenter);

        horizontalLayout_7->addWidget(err_tip);


        verticalLayout->addWidget(widget);

        horizontalLayout_5 = new QHBoxLayout();
        horizontalLayout_5->setObjectName("horizontalLayout_5");
        user_label = new QLabel(registerDialog);
        user_label->setObjectName("user_label");
        user_label->setMinimumSize(QSize(25, 25));

        horizontalLayout_5->addWidget(user_label);

        user_Edit = new QLineEdit(registerDialog);
        user_Edit->setObjectName("user_Edit");

        horizontalLayout_5->addWidget(user_Edit);


        verticalLayout->addLayout(horizontalLayout_5);

        horizontalLayout_4 = new QHBoxLayout();
        horizontalLayout_4->setObjectName("horizontalLayout_4");
        email_label = new QLabel(registerDialog);
        email_label->setObjectName("email_label");
        email_label->setMinimumSize(QSize(25, 25));

        horizontalLayout_4->addWidget(email_label);

        email_edit = new QLineEdit(registerDialog);
        email_edit->setObjectName("email_edit");

        horizontalLayout_4->addWidget(email_edit);


        verticalLayout->addLayout(horizontalLayout_4);

        horizontalLayout_3 = new QHBoxLayout();
        horizontalLayout_3->setObjectName("horizontalLayout_3");
        pass_label = new QLabel(registerDialog);
        pass_label->setObjectName("pass_label");
        pass_label->setMinimumSize(QSize(25, 25));

        horizontalLayout_3->addWidget(pass_label);

        pass_Edit = new QLineEdit(registerDialog);
        pass_Edit->setObjectName("pass_Edit");

        horizontalLayout_3->addWidget(pass_Edit);


        verticalLayout->addLayout(horizontalLayout_3);

        horizontalLayout_2 = new QHBoxLayout();
        horizontalLayout_2->setObjectName("horizontalLayout_2");
        confirm_label = new QLabel(registerDialog);
        confirm_label->setObjectName("confirm_label");
        confirm_label->setMinimumSize(QSize(25, 25));

        horizontalLayout_2->addWidget(confirm_label);

        confirm_Edit = new QLineEdit(registerDialog);
        confirm_Edit->setObjectName("confirm_Edit");

        horizontalLayout_2->addWidget(confirm_Edit);


        verticalLayout->addLayout(horizontalLayout_2);

        horizontalLayout = new QHBoxLayout();
        horizontalLayout->setObjectName("horizontalLayout");
        varify_label = new QLabel(registerDialog);
        varify_label->setObjectName("varify_label");
        varify_label->setMinimumSize(QSize(25, 25));

        horizontalLayout->addWidget(varify_label);

        varify_Edit = new QLineEdit(registerDialog);
        varify_Edit->setObjectName("varify_Edit");

        horizontalLayout->addWidget(varify_Edit);

        get_code = new QPushButton(registerDialog);
        get_code->setObjectName("get_code");
        get_code->setMinimumSize(QSize(25, 25));

        horizontalLayout->addWidget(get_code);


        verticalLayout->addLayout(horizontalLayout);

        verticalSpacer_2 = new QSpacerItem(20, 40, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Expanding);

        verticalLayout->addItem(verticalSpacer_2);

        horizontalLayout_6 = new QHBoxLayout();
        horizontalLayout_6->setObjectName("horizontalLayout_6");
        horizontalSpacer = new QSpacerItem(40, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        horizontalLayout_6->addItem(horizontalSpacer);

        confirm_btn = new QPushButton(registerDialog);
        confirm_btn->setObjectName("confirm_btn");
        confirm_btn->setMinimumSize(QSize(25, 25));

        horizontalLayout_6->addWidget(confirm_btn);

        cancel_btn = new QPushButton(registerDialog);
        cancel_btn->setObjectName("cancel_btn");
        cancel_btn->setMinimumSize(QSize(25, 25));

        horizontalLayout_6->addWidget(cancel_btn);

        horizontalSpacer_2 = new QSpacerItem(40, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        horizontalLayout_6->addItem(horizontalSpacer_2);


        verticalLayout->addLayout(horizontalLayout_6);

        verticalSpacer_3 = new QSpacerItem(20, 40, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Expanding);

        verticalLayout->addItem(verticalSpacer_3);


        verticalLayout_2->addLayout(verticalLayout);


        retranslateUi(registerDialog);

        QMetaObject::connectSlotsByName(registerDialog);
    } // setupUi

    void retranslateUi(QDialog *registerDialog)
    {
        registerDialog->setWindowTitle(QCoreApplication::translate("registerDialog", "Dialog", nullptr));
        err_tip->setText(QCoreApplication::translate("registerDialog", "\351\224\231\350\257\257\346\217\220\347\244\272", nullptr));
        user_label->setText(QCoreApplication::translate("registerDialog", "\347\224\250\346\210\267", nullptr));
        email_label->setText(QCoreApplication::translate("registerDialog", "\351\202\256\347\256\261", nullptr));
        pass_label->setText(QCoreApplication::translate("registerDialog", "\345\257\206\347\240\201", nullptr));
        confirm_label->setText(QCoreApplication::translate("registerDialog", "\347\241\256\350\256\244", nullptr));
        varify_label->setText(QCoreApplication::translate("registerDialog", "\351\252\214\350\257\201\347\240\201", nullptr));
        get_code->setText(QCoreApplication::translate("registerDialog", "\350\216\267\345\217\226", nullptr));
        confirm_btn->setText(QCoreApplication::translate("registerDialog", "\347\241\256\350\256\244", nullptr));
        cancel_btn->setText(QCoreApplication::translate("registerDialog", "\345\217\226\346\266\210", nullptr));
    } // retranslateUi

};

namespace Ui {
    class registerDialog: public Ui_registerDialog {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_REGISTERDIALOG_H
