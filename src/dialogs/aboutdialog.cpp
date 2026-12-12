/***************************************************************************
 * Copyright (C) 2016 by Pablo Daniel Pareja Obregon                       *
 *                                                                         *
 * This is free software; you can redistribute it and/or modify            *
 * it under the terms of the GNU General Public License as published by    *
 * the Free Software Foundation; either version 2, or (at your option)     *
 * any later version.                                                      *
 *                                                                         *
 * This software is distributed in the hope that it will be useful,        *
 * but WITHOUT ANY WARRANTY; without even the implied warranty of          *
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the           *
 * GNU General Public License for more details.                            *
 *                                                                         *
 * You should have received a copy of the GNU General Public License       *
 * along with this package; see the file COPYING.  If not, write to        *
 * the Free Software Foundation, Inc., 51 Franklin Street - Fifth Floor,   *
 * Boston, MA 02110-1301, USA.                                             *
 ***************************************************************************/

#include "aboutdialog.h"

#include "global.h"

namespace Caneda
{
    /*!
     * \brief Constructor.
     *
     * \param parent Parent of the dialog.
     */
    AboutDialog::AboutDialog(QWidget *parent) : QDialog(parent)
    {
        ui.setupUi(this);

        // Header part of the dialog
#ifdef Q_OS_OHOS
        const QString displayName = QGuiApplication::applicationDisplayName();
        setWindowTitle(QStringLiteral("关于%1").arg(displayName));
        ui.labelIcon->setPixmap(QApplication::windowIcon().pixmap(64, 64));
        ui.labelTitle->setText(QStringLiteral("<span style=\"font-size:16pt;\">%1</span>")
                               .arg(displayName.toHtmlEscaped()));

        ui.labelAbout->setText(QStringLiteral(
            "<p>鸿蒙电脑电路原理图编辑与仿真工具</p>"
            "<p><b>开发者</b>　潘孝涛</p>"
            "<p><a href=\"https://xiaotaop.github.io/caneda-harmonyos/privacy/\">隐私政策</a></p>"));
        ui.tabWidget->setTabText(ui.tabWidget->indexOf(ui.tabAbout), QStringLiteral("关于"));
        ui.tabWidget->setTabText(ui.tabWidget->indexOf(ui.tabAuthors), QStringLiteral("上游署名"));
        ui.tabWidget->setTabText(ui.tabWidget->indexOf(ui.tabTranslators), QStringLiteral("上游翻译"));
        ui.tabWidget->setTabText(ui.tabWidget->indexOf(ui.tabLicense), QStringLiteral("开源许可"));

        auto *upstream = new QLabel(ui.tabAuthors);
        upstream->setTextFormat(Qt::RichText);
        upstream->setOpenExternalLinks(true);
        upstream->setText(QStringLiteral(
            "<p>基于开源项目 <a href=\"http://www.caneda.org\">Caneda</a> %1 移植。<br/>"
            "© 2008-2024 Caneda development team</p>").arg(Caneda::version().toHtmlEscaped()));
        ui.verticalLayout_3->insertWidget(1, upstream);
#else
        ui.labelIcon->setPixmap(QPixmap(Caneda::imageDirectory() + "caneda.png"));
        ui.labelTitle->setText("<span style=\"font-weight:0;font-size:16pt;\">Caneda "
                               + Caneda::version() + "</span>");
#endif

        // Text of the license in a read-only text edit
        QFile *file = new QFile(Caneda::baseDirectory() + "COPYING");
        QString text;
        if(!file->exists()) {
            text = QString(tr("The text file that contains the license is not found."));
        }
        else if(!file->open(QIODevice::ReadOnly | QIODevice::Text)) {
            text = QString(tr("The text file that contains the license exists but could not be opened."));
        }
        else {
            QTextStream in(file);
            while(!in.atEnd()) {
                text += in.readLine() + QChar('\n');
            }
            file->close();
        }

        ui.textEditLicense->setPlainText(text);
    }

} // namespace Caneda
