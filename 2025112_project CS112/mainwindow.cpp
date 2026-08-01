#include "mainwindow.h"
#include <QFormLayout>
#include <QDialogButtonBox>
#include <QSpinBox>
#include <QDoubleSpinBox>
#include <QSplitter>
#include <QString>
#include <QApplication>

using namespace std;

// ─────────────────────────────────────────────────────────────────────────────
//  Constructor / Destructor
// ─────────────────────────────────────────────────────────────────────────────
MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    report      = new ReportGenerator(tracker);
    fileHandler = new FileHandler("applications.txt");

    fileHandler->loadFromFile(tracker);

    setupUI();
    applyStyles();
    refreshTable();

    setWindowTitle("Job & Internship Tracker");
    resize(1050, 650);
}

MainWindow::~MainWindow() {
    fileHandler->saveToFile(tracker);
    delete report;
    delete fileHandler;
}

// ─────────────────────────────────────────────────────────────────────────────
//  UI Setup
// ─────────────────────────────────────────────────────────────────────────────
void MainWindow::setupUI() {
    centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);
    mainLayout = new QHBoxLayout(centralWidget);
    mainLayout->setSpacing(0);
    mainLayout->setContentsMargins(0, 0, 0, 0);

    // ── Sidebar ──────────────────────────────────────────────────────────────
    sidebar     = new QFrame();
    sideLayout  = new QVBoxLayout(sidebar);
    sidebar->setFixedWidth(200);
    sideLayout->setContentsMargins(16, 24, 16, 24);
    sideLayout->setSpacing(10);

    titleLabel = new QLabel("JOB TRACKER");
    titleLabel->setAlignment(Qt::AlignCenter);
    titleLabel->setObjectName("titleLabel");

    btnAdd       = new QPushButton("+ Add Application");
    btnUpdate    = new QPushButton("✎ Update Status");
    btnInterview = new QPushButton("+ Add Interview");
    btnSearch    = new QPushButton("⌕ Search");
    btnReport    = new QPushButton(" View Report");

    btnAdd->setObjectName("primaryBtn");
    btnUpdate->setObjectName("sideBtn");
    btnInterview->setObjectName("sideBtn");
    btnSearch->setObjectName("sideBtn");
    btnReport->setObjectName("sideBtn");

    sideLayout->addWidget(titleLabel);
    sideLayout->addSpacing(20);
    sideLayout->addWidget(btnAdd);
    sideLayout->addWidget(btnUpdate);
    sideLayout->addWidget(btnInterview);
    sideLayout->addWidget(btnSearch);
    sideLayout->addWidget(btnReport);
    sideLayout->addStretch();

    // ── Main Area ─────────────────────────────────────────────────────────────
    mainArea       = new QFrame();
    mainAreaLayout = new QVBoxLayout(mainArea);
    mainAreaLayout->setContentsMargins(16, 16, 16, 16);
    mainAreaLayout->setSpacing(10);

    // search bar row
    QHBoxLayout *searchRow = new QHBoxLayout();
    searchBox = new QLineEdit();
    searchBox->setPlaceholderText("Search by company name...");
    btnClearSearch = new QPushButton("✕");
    btnClearSearch->setFixedWidth(36);
    btnClearSearch->setObjectName("clearBtn");
    searchRow->addWidget(searchBox);
    searchRow->addWidget(btnClearSearch);

    // table
    table = new QTableWidget();
    table->setColumnCount(5);
    table->setHorizontalHeaderLabels({"#", "Company", "Role", "Type", "Status"});
    table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    table->horizontalHeader()->setSectionResizeMode(0, QHeaderView::Fixed);
    table->setColumnWidth(0, 40);
    table->setSelectionBehavior(QAbstractItemView::SelectRows);
    table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    table->verticalHeader()->setVisible(false);
    table->setAlternatingRowColors(true);

    // detail panel
    detailPanel = new QTextEdit();
    detailPanel->setReadOnly(true);
    detailPanel->setFixedHeight(180);
    detailPanel->setPlaceholderText("Click a row to see full details...");

    mainAreaLayout->addLayout(searchRow);
    mainAreaLayout->addWidget(table);
    mainAreaLayout->addWidget(detailPanel);

    // ── Assemble ──────────────────────────────────────────────────────────────
    mainLayout->addWidget(sidebar);
    mainLayout->addWidget(mainArea);

    // ── Connections ───────────────────────────────────────────────────────────
    connect(btnAdd,       &QPushButton::clicked, this, &MainWindow::onAddApplication);
    connect(btnUpdate,    &QPushButton::clicked, this, &MainWindow::onUpdateStatus);
    connect(btnInterview, &QPushButton::clicked, this, &MainWindow::onAddInterview);
    connect(btnSearch,    &QPushButton::clicked, this, &MainWindow::onSearch);
    connect(btnReport,    &QPushButton::clicked, this, &MainWindow::onViewReport);
    connect(btnClearSearch, &QPushButton::clicked, this, &MainWindow::onClearSearch);
    connect(table, &QTableWidget::cellClicked, this, &MainWindow::onRowClicked);
    connect(searchBox, &QLineEdit::returnPressed, this, &MainWindow::onSearch);
}

// ─────────────────────────────────────────────────────────────────────────────
//  Styles
// ─────────────────────────────────────────────────────────────────────────────
void MainWindow::applyStyles() {
    qApp->setStyleSheet(R"(
        QMainWindow, QWidget {
            background-color: #1e1e2e;
            color: #cdd6f4;
            font-family: 'Segoe UI';
            font-size: 13px;
        }
        QFrame#sidebar {
            background-color: #181825;
            border-right: 1px solid #313244;
        }
        QLabel#titleLabel {
            color: #cba6f7;
            font-size: 15px;
            font-weight: bold;
            letter-spacing: 2px;
        }
        QPushButton#primaryBtn {
            background-color: #cba6f7;
            color: #1e1e2e;
            border: none;
            border-radius: 8px;
            padding: 10px;
            font-weight: bold;
        }
        QPushButton#primaryBtn:hover {
            background-color: #b4befe;
        }
        QPushButton#sideBtn {
            background-color: #313244;
            color: #cdd6f4;
            border: none;
            border-radius: 8px;
            padding: 10px;
            text-align: left;
        }
        QPushButton#sideBtn:hover {
            background-color: #45475a;
        }
        QPushButton#clearBtn {
            background-color: #313244;
            color: #f38ba8;
            border: none;
            border-radius: 6px;
        }
        QPushButton#clearBtn:hover {
            background-color: #f38ba8;
            color: #1e1e2e;
        }
        QLineEdit {
            background-color: #313244;
            border: 1px solid #45475a;
            border-radius: 6px;
            padding: 6px 10px;
            color: #cdd6f4;
        }
        QLineEdit:focus {
            border: 1px solid #cba6f7;
        }
        QTableWidget {
            background-color: #181825;
            border: 1px solid #313244;
            border-radius: 8px;
            gridline-color: #313244;
            alternate-background-color: #1e1e2e;
        }
        QTableWidget::item:selected {
            background-color: #45475a;
            color: #cdd6f4;
        }
        QHeaderView::section {
            background-color: #313244;
            color: #a6adc8;
            padding: 8px;
            border: none;
            font-weight: bold;
        }
        QTextEdit {
            background-color: #181825;
            border: 1px solid #313244;
            border-radius: 8px;
            padding: 8px;
            color: #cdd6f4;
        }
        QDialog {
            background-color: #1e1e2e;
            color: #cdd6f4;
        }
        QComboBox {
            background-color: #313244;
            border: 1px solid #45475a;
            border-radius: 6px;
            padding: 6px 10px;
            color: #cdd6f4;
        }
        QComboBox::drop-down { border: none; }
        QComboBox QAbstractItemView {
            background-color: #313244;
            color: #cdd6f4;
            selection-background-color: #45475a;
        }
        QSpinBox, QDoubleSpinBox {
            background-color: #313244;
            border: 1px solid #45475a;
            border-radius: 6px;
            padding: 6px;
            color: #cdd6f4;
        }
        QDialogButtonBox QPushButton {
            background-color: #cba6f7;
            color: #1e1e2e;
            border: none;
            border-radius: 6px;
            padding: 8px 20px;
            font-weight: bold;
            min-width: 80px;
        }
        QDialogButtonBox QPushButton:hover {
            background-color: #b4befe;
        }
        QLabel { color: #cdd6f4; }
        QScrollBar:vertical {
            background: #1e1e2e;
            width: 8px;
        }
        QScrollBar::handle:vertical {
            background: #45475a;
            border-radius: 4px;
        }
    )");

    sidebar->setObjectName("sidebar");
}

// ─────────────────────────────────────────────────────────────────────────────
//  Refresh Table
// ─────────────────────────────────────────────────────────────────────────────
void MainWindow::refreshTable() {
    refreshTable("");
}

void MainWindow::refreshTable(const QString& filter) {
    table->setRowCount(0);
    auto apps = tracker.getApplications();
    int row = 0;

    for (int i = 0; i < (int)apps.size(); i++) {
        Application* app = apps[i];
        QString company = QString::fromStdString(app->getCompany().getName());

        if (!filter.isEmpty() &&
            !company.toLower().contains(filter.toLower())) continue;

        table->insertRow(row);
        table->setItem(row, 0, new QTableWidgetItem(QString::number(i + 1)));
        table->setItem(row, 1, new QTableWidgetItem(company));
        table->setItem(row, 2, new QTableWidgetItem(QString::fromStdString(app->getRole())));
        table->setItem(row, 3, new QTableWidgetItem(QString::fromStdString(app->getType())));

        QString status = QString::fromStdString(app->getStatus());
        QTableWidgetItem* statusItem = new QTableWidgetItem(status);
        statusItem->setForeground(QColor(statusColor(status)));
        statusItem->setFont(QFont("Segoe UI", 12, QFont::Bold));
        table->setItem(row, 4, statusItem);

        table->setRowHeight(row, 36);
        row++;
    }

    detailPanel->clear();
}

// ─────────────────────────────────────────────────────────────────────────────
//  Row Clicked — show details
// ─────────────────────────────────────────────────────────────────────────────
void MainWindow::onRowClicked(int row, int) {
    QTableWidgetItem* idItem = table->item(row, 0);
    if (!idItem) return;

    int index = idItem->text().toInt() - 1;
    showDetails(index);
}

void MainWindow::showDetails(int index) {
    auto apps = tracker.getApplications();
    if (index < 0 || index >= (int)apps.size()) return;

    Application* app = apps[index];

    QString html;
    html += "<b style='color:#cba6f7;font-size:14px;'>" +
            QString::fromStdString(app->getCompany().getName()) + "</b>";
    html += " &nbsp;|&nbsp; " + QString::fromStdString(app->getRole());
    html += "<br><span style='color:#a6adc8;'>Location:</span> " +
            QString::fromStdString(app->getCompany().getLocation());
    html += " &nbsp;|&nbsp; <span style='color:#a6adc8;'>Industry:</span> " +
            QString::fromStdString(app->getCompany().getIndustry());
    html += "<br><span style='color:#a6adc8;'>Applied:</span> " +
            QString::fromStdString(app->getDateApplied());
    html += " &nbsp;|&nbsp; <span style='color:#a6adc8;'>Deadline:</span> " +
            QString::fromStdString(app->getDeadline());

    QString status = QString::fromStdString(app->getStatus());
    html += " &nbsp;|&nbsp; <span style='color:#a6adc8;'>Status:</span> <b style='color:" +
            statusColor(status) + ";'>" + status + "</b>";

    // extra field
    InternshipApplication* intern = dynamic_cast<InternshipApplication*>(app);
    JobApplication*        job    = dynamic_cast<JobApplication*>(app);
    if (intern)
        html += "<br><span style='color:#a6adc8;'>Duration:</span> " +
                QString::fromStdString(intern->getDuration());
    else if (job)
        html += "<br><span style='color:#a6adc8;'>Expected Salary:</span> " +
                QString::number(job->getSalaryExpected());

    // interviews
    auto interviews = app->getInterviews();
    if (!interviews.empty()) {
        html += "<br><br><b style='color:#a6e3a1;'>Interviews:</b>";
        for (Interview* iv : interviews) {
            TechnicalInterview* tech = dynamic_cast<TechnicalInterview*>(iv);
            HRInterview*        hr   = dynamic_cast<HRInterview*>(iv);

            html += "<br>• <span style='color:#89dceb;'>";
            if (tech)
                html += "Technical</span> — Topic: " +
                        QString::fromStdString(tech->getTopic()) +
                        " | Difficulty: " + QString::number(tech->getDifficultyRating()) +
                        "/5 | Result: " + QString::fromStdString(tech->getResult());
            else if (hr)
                html += "HR</span> — Interviewer: " +
                        QString::fromStdString(hr->getInterviewerName()) +
                        " | Result: " + QString::fromStdString(hr->getResult());
        }
    } else {
        html += "<br><span style='color:#6c7086;'>No interviews added yet.</span>";
    }

    detailPanel->setHtml(html);
}

// ─────────────────────────────────────────────────────────────────────────────
//  Add Application Dialog
// ─────────────────────────────────────────────────────────────────────────────
void MainWindow::onAddApplication() {
    QDialog dialog(this);
    dialog.setWindowTitle("Add New Application");
    dialog.setMinimumWidth(400);

    QFormLayout *form = new QFormLayout(&dialog);
    form->setSpacing(10);
    form->setContentsMargins(20, 20, 20, 20);

    QComboBox *typeBox = new QComboBox();
    typeBox->addItems({"Internship", "Job"});

    QLineEdit *compName  = new QLineEdit();
    QLineEdit *location  = new QLineEdit();
    QLineEdit *industry  = new QLineEdit();
    QLineEdit *role      = new QLineEdit();
    QLineEdit *dateApp   = new QLineEdit();
    QLineEdit *deadline  = new QLineEdit();

    dateApp->setPlaceholderText("YYYY-MM-DD");
    deadline->setPlaceholderText("YYYY-MM-DD");

    // extra field — switches between duration and salary
    QLineEdit    *duration = new QLineEdit();
    QDoubleSpinBox *salary = new QDoubleSpinBox();
    salary->setMaximum(9999999);
    salary->setPrefix("PKR ");
    salary->setVisible(false);
    duration->setPlaceholderText("e.g. 3 months");

    QLabel *extraLabel = new QLabel("Duration:");

    form->addRow("Type:",         typeBox);
    form->addRow("Company:",      compName);
    form->addRow("Location:",     location);
    form->addRow("Industry:",     industry);
    form->addRow("Role:",         role);
    form->addRow("Date Applied:", dateApp);
    form->addRow("Deadline:",     deadline);
    form->addRow(extraLabel,      duration);
    form->addRow("",              salary);

    connect(typeBox, &QComboBox::currentTextChanged, [&](const QString& t) {
        bool isJob = (t == "Job");
        extraLabel->setText(isJob ? "Expected Salary:" : "Duration:");
        duration->setVisible(!isJob);
        salary->setVisible(isJob);
    });

    QDialogButtonBox *buttons = new QDialogButtonBox(
        QDialogButtonBox::Ok | QDialogButtonBox::Cancel);
    form->addRow(buttons);

    connect(buttons, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);
    connect(buttons, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);

    if (dialog.exec() == QDialog::Accepted) {
        Company company(
            compName->text().toStdString(),
            location->text().toStdString(),
            industry->text().toStdString()
            );

        Application* app = nullptr;

        if (typeBox->currentText() == "Internship") {
            app = new InternshipApplication(
                company,
                role->text().toStdString(),
                dateApp->text().toStdString(),
                deadline->text().toStdString(),
                duration->text().toStdString()
                );
        } else {
            app = new JobApplication(
                company,
                role->text().toStdString(),
                dateApp->text().toStdString(),
                deadline->text().toStdString(),
                salary->value()
                );
        }

        tracker.addApplication(app);
        refreshTable();
        QMessageBox::information(this, "Success", "Application added successfully!");
    }
}

// ─────────────────────────────────────────────────────────────────────────────
//  Update Status Dialog
// ─────────────────────────────────────────────────────────────────────────────
void MainWindow::onUpdateStatus() {
    if (tracker.getCount() == 0) {
        QMessageBox::information(this, "Info", "No applications found.");
        return;
    }

    QDialog dialog(this);
    dialog.setWindowTitle("Update Status");
    dialog.setMinimumWidth(350);

    QFormLayout *form = new QFormLayout(&dialog);
    form->setSpacing(10);
    form->setContentsMargins(20, 20, 20, 20);

    QComboBox *appBox = new QComboBox();
    auto apps = tracker.getApplications();
    for (int i = 0; i < (int)apps.size(); i++) {
        appBox->addItem(QString::number(i+1) + ". " +
                        QString::fromStdString(apps[i]->getCompany().getName()) +
                        " — " + QString::fromStdString(apps[i]->getRole()));
    }

    QComboBox *statusBox = new QComboBox();
    statusBox->addItems({"Applied", "Interview", "Offered", "Rejected", "Ghosted"});

    form->addRow("Application:", appBox);
    form->addRow("New Status:",  statusBox);

    QDialogButtonBox *buttons = new QDialogButtonBox(
        QDialogButtonBox::Ok | QDialogButtonBox::Cancel);
    form->addRow(buttons);

    connect(buttons, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);
    connect(buttons, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);

    if (dialog.exec() == QDialog::Accepted) {
        tracker.updateStatus(appBox->currentIndex(),
                             statusBox->currentText().toStdString());
        refreshTable();
        QMessageBox::information(this, "Success", "Status updated!");
    }
}

// ─────────────────────────────────────────────────────────────────────────────
//  Add Interview Dialog
// ─────────────────────────────────────────────────────────────────────────────
void MainWindow::onAddInterview() {
    if (tracker.getCount() == 0) {
        QMessageBox::information(this, "Info", "No applications found.");
        return;
    }

    QDialog dialog(this);
    dialog.setWindowTitle("Add Interview Round");
    dialog.setMinimumWidth(400);

    QFormLayout *form = new QFormLayout(&dialog);
    form->setSpacing(10);
    form->setContentsMargins(20, 20, 20, 20);

    QComboBox *appBox = new QComboBox();
    auto apps = tracker.getApplications();
    for (int i = 0; i < (int)apps.size(); i++) {
        appBox->addItem(QString::number(i+1) + ". " +
                        QString::fromStdString(apps[i]->getCompany().getName()));
    }

    QComboBox *typeBox = new QComboBox();
    typeBox->addItems({"Technical", "HR"});

    QLineEdit *date   = new QLineEdit(); date->setPlaceholderText("YYYY-MM-DD");
    QLineEdit *notes  = new QLineEdit();
    QComboBox *result = new QComboBox();
    result->addItems({"Pending", "Passed", "Failed"});

    // technical fields
    QLineEdit *topic      = new QLineEdit();
    QSpinBox  *difficulty = new QSpinBox();
    difficulty->setRange(1, 5);

    // HR field
    QLineEdit *interviewer = new QLineEdit();
    interviewer->setVisible(false);

    QLabel *topicLabel      = new QLabel("Topic:");
    QLabel *diffLabel       = new QLabel("Difficulty (1-5):");
    QLabel *interviewerLabel= new QLabel("Interviewer:");
    interviewerLabel->setVisible(false);

    form->addRow("Application:", appBox);
    form->addRow("Type:",        typeBox);
    form->addRow("Date:",        date);
    form->addRow("Notes:",       notes);
    form->addRow("Result:",      result);
    form->addRow(topicLabel,     topic);
    form->addRow(diffLabel,      difficulty);
    form->addRow(interviewerLabel, interviewer);

    connect(typeBox, &QComboBox::currentTextChanged, [&](const QString& t) {
        bool isTech = (t == "Technical");
        topic->setVisible(isTech);      topicLabel->setVisible(isTech);
        difficulty->setVisible(isTech); diffLabel->setVisible(isTech);
        interviewer->setVisible(!isTech); interviewerLabel->setVisible(!isTech);
    });

    QDialogButtonBox *buttons = new QDialogButtonBox(
        QDialogButtonBox::Ok | QDialogButtonBox::Cancel);
    form->addRow(buttons);

    connect(buttons, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);
    connect(buttons, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);

    if (dialog.exec() == QDialog::Accepted) {
        Interview* iv = nullptr;
        if (typeBox->currentText() == "Technical") {
            iv = new TechnicalInterview(
                date->text().toStdString(),
                notes->text().toStdString(),
                result->currentText().toStdString(),
                topic->text().toStdString(),
                difficulty->value()
                );
        } else {
            iv = new HRInterview(
                date->text().toStdString(),
                notes->text().toStdString(),
                result->currentText().toStdString(),
                interviewer->text().toStdString()
                );
        }
        tracker.addInterviewTo(appBox->currentIndex(), iv);
        QMessageBox::information(this, "Success", "Interview added!");
    }
}

// ─────────────────────────────────────────────────────────────────────────────
//  Search
// ─────────────────────────────────────────────────────────────────────────────
void MainWindow::onSearch() {
    refreshTable(searchBox->text());
}

void MainWindow::onClearSearch() {
    searchBox->clear();
    refreshTable();
}

// ─────────────────────────────────────────────────────────────────────────────
//  Report Dialog
// ─────────────────────────────────────────────────────────────────────────────
void MainWindow::onViewReport() {
    auto apps = tracker.getApplications();
    int total = tracker.getCount();
    int internships = 0, jobs = 0;
    int applied = 0, interview = 0, offered = 0, rejected = 0, ghosted = 0;

    for (Application* app : apps) {
        if (app->getType() == "Internship") internships++; else jobs++;
        string s = app->getStatus();
        if      (s == "Applied")   applied++;
        else if (s == "Interview") interview++;
        else if (s == "Offered")   offered++;
        else if (s == "Rejected")  rejected++;
        else if (s == "Ghosted")   ghosted++;
    }

    double rate = total > 0 ? (offered * 100.0 / total) : 0;

    QString html;
    html += "<h2 style='color:#cba6f7;'>Summary Report</h2>";
    html += "<hr style='border-color:#313244;'/>";
    html += "<b>Total Applications:</b> " + QString::number(total) + "<br>";
    html += "<b>Internships:</b> " + QString::number(internships) +
            " &nbsp;|&nbsp; <b>Jobs:</b> " + QString::number(jobs) + "<br><br>";

    html += "<b style='color:#a6adc8;'>By Status:</b><br>";
    html += "Applied &nbsp;&nbsp;&nbsp;&nbsp;: <b>" + QString::number(applied)   + "</b><br>";
    html += "<span style='color:#f9e2af;'>Interview</span> : <b>" + QString::number(interview) + "</b><br>";
    html += "<span style='color:#a6e3a1;'>Offered</span> &nbsp;&nbsp;: <b>" + QString::number(offered)   + "</b><br>";
    html += "<span style='color:#f38ba8;'>Rejected</span> &nbsp;: <b>" + QString::number(rejected)  + "</b><br>";
    html += "<span style='color:#6c7086;'>Ghosted</span> &nbsp;&nbsp;: <b>" + QString::number(ghosted)   + "</b><br><br>";
    html += "<b>Success Rate:</b> <span style='color:#a6e3a1;font-size:16px;'>" +
            QString::number(rate, 'f', 1) + "%</span>";

    QDialog dialog(this);
    dialog.setWindowTitle("Report");
    dialog.setMinimumSize(350, 350);

    QVBoxLayout *layout = new QVBoxLayout(&dialog);
    layout->setContentsMargins(20, 20, 20, 20);

    QTextEdit *text = new QTextEdit();
    text->setReadOnly(true);
    text->setHtml(html);

    QDialogButtonBox *buttons = new QDialogButtonBox(QDialogButtonBox::Ok);
    connect(buttons, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);

    layout->addWidget(text);
    layout->addWidget(buttons);
    dialog.exec();
}

// ─────────────────────────────────────────────────────────────────────────────
//  Status Color Helper
// ─────────────────────────────────────────────────────────────────────────────
QString MainWindow::statusColor(const QString& status) {
    if (status == "Offered")   return "#a6e3a1";
    if (status == "Interview") return "#f9e2af";
    if (status == "Rejected")  return "#f38ba8";
    if (status == "Ghosted")   return "#6c7086";
    return "#cdd6f4";
}
