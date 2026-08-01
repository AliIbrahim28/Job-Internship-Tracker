#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTableWidget>
#include <QPushButton>
#include <QLabel>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QWidget>
#include <QDialog>
#include <QLineEdit>
#include <QComboBox>
#include <QTextEdit>
#include <QMessageBox>
#include <QHeaderView>
#include <QFrame>

#include "tracker.h"
#include "reportgenerator.h"
#include "FileHandler.h"
#include "internshipapplication.h"
#include "jobapplication.h"
#include "technicalinterview.h"
#include "HRinterview.h"

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void onAddApplication();
    void onUpdateStatus();
    void onAddInterview();
    void onSearch();
    void onViewReport();
    void onRowClicked(int row, int col);
    void onClearSearch();

private:
    // ── core objects ──────────────────────────────
    Tracker         tracker;
    ReportGenerator *report;
    FileHandler     *fileHandler;

    // ── UI layout ─────────────────────────────────
    QWidget     *centralWidget;
    QHBoxLayout *mainLayout;

    // sidebar
    QFrame      *sidebar;
    QVBoxLayout *sideLayout;
    QLabel      *titleLabel;
    QPushButton *btnAdd;
    QPushButton *btnUpdate;
    QPushButton *btnInterview;
    QPushButton *btnSearch;
    QPushButton *btnReport;

    // search bar
    QLineEdit   *searchBox;
    QPushButton *btnClearSearch;

    // main area
    QFrame      *mainArea;
    QVBoxLayout *mainAreaLayout;
    QTableWidget *table;
    QTextEdit   *detailPanel;

    // ── helpers ───────────────────────────────────
    void setupUI();
    void applyStyles();
    void refreshTable();
    void refreshTable(const QString& filter);
    void showDetails(int index);
    QString statusColor(const QString& status);
};

#endif // MAINWINDOW_H
