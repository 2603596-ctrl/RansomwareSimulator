#include <QApplication>
#include <QMainWindow>
#include <QWidget>
#include <QFrame>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QStackedWidget>
#include <QMessageBox>
#include <QFile>
#include <QDir>
#include <QCheckBox>
#include <QStatusBar>
#include <QButtonGroup>

const QString SANDBOX = "./SandboxFiles";
const QString BACKUP = "./SandboxFiles/Backup";
const char XOR_KEY = 'K';
const QStringList SAMPLES = {"notes.txt", "grades.txt"};

// Creates sample files if they don't exist yet
void createSampleFiles() {
    QDir().mkpath(SANDBOX);
    for (const QString &name : SAMPLES) {
        QString path = SANDBOX + "/" + name;
        if (!QFile::exists(path) && !QFile::exists(path + ".locked")) {
            QFile file(path);
            if (file.open(QIODevice::WriteOnly | QIODevice::Text)) {
                file.write(name == "notes.txt" ? "Cyber Security Educational Demonstration\n" : "Sample Grade: A\n");
                file.close();
            }
        }
    }
}

// XOR encrypts or decrypts a file
bool transformFile(const QString &input, const QString &output) {
    QFile in(input);
    if (!in.open(QIODevice::ReadOnly)) return false;
    QByteArray data = in.readAll();
    in.close();

    for (int i = 0; i < data.size(); ++i)
        data[i] = data[i] ^ XOR_KEY;

    QFile out(output);
    if (!out.open(QIODevice::WriteOnly)) return false;
    out.write(data);
    out.close();
    return true;
}

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    MainWindow() {
        setWindowTitle("CyberGuard | Ransomware Awareness Simulator");
        resize(1050, 680);
        createSampleFiles();

        setStyleSheet(R"(
            QMainWindow { background-color: #0b1220; }
            QWidget { color: #e5edf7; font-family: 'Segoe UI', Sans-Serif; font-size: 14px; }
            QFrame#sidebar { background-color: #101b2d; border-right: 1px solid #23334a; }
            QLabel#brand { color: #ffffff; font-size: 22px; font-weight: bold; }
            QLabel#subtitle { color: #8194ad; font-size: 11px; }
            QPushButton#nav { background: transparent; color: #a9bad0; text-align: left; padding: 12px 14px; border: none; border-radius: 8px; }
            QPushButton#nav:hover { background-color: #1d2d43; color: white; }
            QPushButton#nav:checked { background-color: #123d59; color: #4bd4ee; font-weight: bold; border-left: 3px solid #35c9e8; }
            QLabel#pageTitle { font-size: 25px; font-weight: bold; color: #ffffff; }
            QLabel#muted { color: #91a4bd; }
            QFrame#card { background-color: #142238; border: 1px solid #263a55; border-radius: 12px; }
            QFrame#hero { background-color: #102d47; border: 1px solid #236080; border-radius: 15px; }
            QLabel#cardTitle { font-size: 16px; font-weight: bold; color: #ffffff; }
            QPushButton#primary { background-color: #087eaa; color: white; border: none; border-radius: 8px; padding: 12px 20px; font-weight: bold; }
            QPushButton#primary:hover { background-color: #0b9bc9; }
            QPushButton#danger { background-color: #9d3546; color: white; border: none; border-radius: 8px; padding: 12px 20px; font-weight: bold; }
            QPushButton#danger:hover { background-color: #c34458; }
            QPushButton#secondary { background-color: #263a55; color: #e5edf7; border: 1px solid #3a506c; border-radius: 8px; padding: 11px 18px; }
            QPushButton#secondary:hover { background-color: #344d6b; }
            QStatusBar { background-color: #101b2d; color: #91a4bd; border-top: 1px solid #263a55; }
        )");

        QWidget *central = new QWidget;
        setCentralWidget(central);
        QHBoxLayout *root = new QHBoxLayout(central);
        root->setContentsMargins(0, 0, 0, 0);

        // Sidebar
        QFrame *sidebar = new QFrame;
        sidebar->setObjectName("sidebar");
        sidebar->setFixedWidth(235);
        QVBoxLayout *side = new QVBoxLayout(sidebar);
        side->setContentsMargins(16, 22, 16, 18);
        side->addWidget(makeLabel("CYBERGUARD", "brand"));
        side->addWidget(makeLabel("RANSOMWARE AWARENESS SYSTEM", "subtitle"));
        side->addSpacing(20);
        side->addWidget(makeLabel("MAIN MENU", "subtitle"));

        pages = new QStackedWidget;
        QButtonGroup *navGroup = new QButtonGroup(this);
        QStringList tabs = {
            "01   Dashboard",
            "02   Simulation",
            "03   Awareness",
            "04   Prevention",
            "05   Decrypt Simulation",
            "06   Backup & Recovery",
            "07   About Project"
        };

        for (int i = 0; i < tabs.size(); ++i) {
            QPushButton *b = new QPushButton(tabs[i]);
            b->setObjectName("nav");
            b->setCheckable(true);
            b->setCursor(Qt::PointingHandCursor);
            navGroup->addButton(b, i);
            side->addWidget(b);
            navButtons.append(b);
        }
        side->addStretch();
        side->addWidget(makeLabel("Cyber Security | Qt6 + C++", "muted"));

        root->addWidget(sidebar);
        root->addWidget(pages, 1);

        buildAllPages();

        connect(navGroup, QOverload<int>::of(&QButtonGroup::idClicked), this, [this](int id) {
            openTab(id);
        });

        openTab(0);
    }

private:
    QStackedWidget *pages;
    QList<QPushButton*> navButtons;

    QLabel *makeLabel(const QString &text, const QString &style = "") {
        QLabel *l = new QLabel(text);
        if (!style.isEmpty()) l->setObjectName(style);
        l->setWordWrap(true);
        return l;
    }

    QPushButton *makeButton(const QString &text, const QString &style = "primary") {
        QPushButton *b = new QPushButton(text);
        b->setObjectName(style);
        b->setCursor(Qt::PointingHandCursor);
        return b;
    }

    QFrame *makeCard(const QString &title, const QString &desc) {
        QFrame *card = new QFrame;
        card->setObjectName("card");
        QVBoxLayout *v = new QVBoxLayout(card);
        v->setContentsMargins(20, 18, 20, 18);
        v->addWidget(makeLabel(title, "cardTitle"));
        v->addWidget(makeLabel(desc, "muted"));
        return card;
    }

    QVBoxLayout *createPage(const QString &title, const QString &desc) {
        QWidget *page = new QWidget;
        QVBoxLayout *layout = new QVBoxLayout(page);
        layout->setContentsMargins(30, 25, 30, 25);
        layout->addWidget(makeLabel(title, "pageTitle"));
        layout->addWidget(makeLabel(desc, "muted"));
        layout->addSpacing(15);
        pages->addWidget(page);
        return layout;
    }

    void openTab(int index) {
        navButtons[index]->setChecked(true);
        pages->setCurrentIndex(index);
        statusBar()->showMessage("Opened: " + navButtons[index]->text(), 2500);
    }

    void buildAllPages() {
        // --- 01. DASHBOARD ---
        QVBoxLayout *p1 = createPage("Dashboard", "Welcome to CyberGuard — Ransomware Awareness and Recovery Simulator.");
        QFrame *hero = new QFrame;
        hero->setObjectName("hero");
        QVBoxLayout *hv = new QVBoxLayout(hero);
        hv->setContentsMargins(25, 25, 25, 25);
        hv->addWidget(makeLabel("PROTECT • DETECT • RECOVER", "subtitle"));
        hv->addWidget(makeLabel("Understand Ransomware.\nBuild Better Security Habits.", "pageTitle"));
        hv->addWidget(makeLabel("An educational environment demonstrating ransomware concepts, security awareness, prevention and safe recovery."));
        QPushButton *startBtn = makeButton("Open Simulation");
        connect(startBtn, &QPushButton::clicked, this, [this]() { openTab(1); });
        hv->addWidget(startBtn, 0, Qt::AlignLeft);
        p1->addWidget(hero);

        QGridLayout *g1 = new QGridLayout;
        g1->addWidget(makeCard("Simulation", "Explore a controlled file-encryption demonstration."), 0, 0);
        g1->addWidget(makeCard("Security Awareness", "Recognize suspicious messages and online threats."), 0, 1);
        g1->addWidget(makeCard("Prevention", "Learn practical methods to improve digital security."), 1, 0);
        g1->addWidget(makeCard("Recovery", "Restore sample files and understand backup strategies."), 1, 1);
        p1->addLayout(g1);
        p1->addStretch();

        // --- 02. SIMULATION ---
        QVBoxLayout *p2 = createPage("Ransomware Simulation", "A controlled educational demonstration using sample sandbox files.");
        p2->addWidget(makeCard("SANDBOX PROTECTION", "Only notes.txt and grades.txt inside ./SandboxFiles are used. No system-wide files are touched."));
        p2->addWidget(makeCard("How the demonstration works",
            "1. The application encrypts notes.txt and grades.txt into .locked files.\n"
            "2. It generates a README_DECRYPT.txt ransom note.\n"
            "3. Open '05 Decrypt Simulation' or '06 Backup & Recovery' to restore them."));

        QHBoxLayout *simBtns = new QHBoxLayout;
        QPushButton *runBtn = makeButton("Start Sandbox Demonstration", "danger");
        QPushButton *toDecBtn = makeButton("Go to Decrypt Simulation", "secondary");
        simBtns->addWidget(runBtn);
        simBtns->addWidget(toDecBtn);
        simBtns->addStretch();
        p2->addLayout(simBtns);
        p2->addStretch();

        connect(toDecBtn, &QPushButton::clicked, this, [this]() { openTab(4); });
        connect(runBtn, &QPushButton::clicked, this, [this]() {
            createSampleFiles();
            int count = 0;
            for (const QString &name : SAMPLES) {
                QString orig = SANDBOX + "/" + name;
                QString locked = orig + ".locked";
                if (QFile::exists(orig) && transformFile(orig, locked)) {
                    QFile::remove(orig);
                    count++;
                }
            }
            if (count == 0) {
                QMessageBox::information(this, "Already Locked", "Sample files are already encrypted! Go to Decrypt Simulation to restore them.");
                return;
            }
            QFile note(SANDBOX + "/README_DECRYPT.txt");
            if (note.open(QIODevice::WriteOnly | QIODevice::Text)) {
                note.write("SIMULATION ONLY: Your sandbox files are locked.\nUse Decrypt Simulation to restore them.\n");
                note.close();
            }
            QMessageBox::warning(this, "SECURITY ALERT",
                QString("Ransomware Simulation Complete!\n\n%1 sample files in ./SandboxFiles were encrypted (.locked).\nYour real computer files are completely safe.").arg(count));
        });

        // --- 03. AWARENESS ---
        QVBoxLayout *p3 = createPage("Security Awareness", "Learn how to identify common ransomware warning signs.");
        QGridLayout *g3 = new QGridLayout;
        g3->addWidget(makeCard("01 | Phishing Emails", "Be careful with unexpected emails, unknown attachments and messages creating urgency."), 0, 0);
        g3->addWidget(makeCard("02 | Suspicious Links", "Check website addresses before opening links. Avoid unfamiliar domains."), 0, 1);
        g3->addWidget(makeCard("03 | Unknown Downloads", "Download software only from trusted sources. Avoid .pdf.exe files."), 1, 0);
        g3->addWidget(makeCard("04 | Security Alerts", "Pay attention to unusual account activity and antivirus warnings."), 1, 1);
        p3->addLayout(g3);

        QFrame *chkCard = makeCard("Awareness Checklist", "Select the security habits you already follow:");
        for (const QString &item : {"I check the sender before trusting an email.", "I avoid opening unknown attachments.", "I verify links before visiting websites.", "I download files only from trusted sources."})
            qobject_cast<QVBoxLayout*>(chkCard->layout())->addWidget(new QCheckBox(item));
        p3->addWidget(chkCard);
        p3->addStretch();

        // --- 04. PREVENTION ---
        QVBoxLayout *p4 = createPage("Prevention Center", "Recommended security practices for protecting digital information.");
        QGridLayout *g4 = new QGridLayout;
        g4->addWidget(makeCard("Strong Passwords", "Use unique passwords for different accounts and keep credentials private."), 0, 0);
        g4->addWidget(makeCard("Multi-Factor Authentication", "Enable MFA wherever available to add another layer of account protection."), 0, 1);
        g4->addWidget(makeCard("Software Updates", "Keep your operating system and applications updated to receive security fixes."), 1, 0);
        g4->addWidget(makeCard("Security Software", "Keep real-time antivirus active and avoid running daily tasks as root/admin."), 1, 1);
        p4->addLayout(g4);
        p4->addStretch();

        // --- 05. DECRYPT SIMULATION ---
        QVBoxLayout *p5 = createPage("Decrypt Simulation", "Restore your encrypted .locked sandbox files back to normal.");
        p5->addWidget(makeCard("Symmetric XOR Decryption",
            "Because XOR encryption is reversible (Data ^ Key ^ Key = Data), clicking the button below "
            "decrypts notes.txt.locked and grades.txt.locked and deletes the ransom note."));

        QPushButton *decBtn = makeButton("Decrypt & Restore Files");
        p5->addWidget(decBtn, 0, Qt::AlignLeft);
        p5->addStretch();

        connect(decBtn, &QPushButton::clicked, this, [this]() {
            int restored = 0;
            for (const QString &name : SAMPLES) {
                QString orig = SANDBOX + "/" + name;
                QString locked = orig + ".locked";
                if (QFile::exists(locked) && transformFile(locked, orig)) {
                    QFile::remove(locked);
                    restored++;
                }
            }
            QFile::remove(SANDBOX + "/README_DECRYPT.txt");

            if (restored > 0)
                QMessageBox::information(this, "Decryption Complete", QString("Successfully decrypted and restored %1 sandbox files!").arg(restored));
            else
                QMessageBox::information(this, "Nothing to Decrypt", "No .locked files found. Run the simulation first.");
        });

        // --- 06. BACKUP & RECOVERY ---
        QVBoxLayout *p6 = createPage("Backup & Recovery", "Protect your files using the 3-2-1 Backup Strategy.");
        p6->addWidget(makeCard("The 3-2-1 Backup Rule",
            "• 3 Copies of Data: Keep your primary files plus two backups.\n"
            "• 2 Different Media: Store copies on separate devices (e.g., PC + USB drive).\n"
            "• 1 Offline Copy: Keep one backup disconnected so ransomware cannot reach it."));

        QHBoxLayout *bkpBtns = new QHBoxLayout;
        QPushButton *saveBkpBtn = makeButton("Create Clean Backup");
        QPushButton *restBkpBtn = makeButton("Restore from Backup", "secondary");
        bkpBtns->addWidget(saveBkpBtn);
        bkpBtns->addWidget(restBkpBtn);
        bkpBtns->addStretch();
        p6->addLayout(bkpBtns);
        p6->addStretch();

        connect(saveBkpBtn, &QPushButton::clicked, this, [this]() {
            QDir().mkpath(BACKUP);
            int saved = 0;
            for (const QString &name : SAMPLES) {
                QString src = SANDBOX + "/" + name;
                QString dst = BACKUP + "/" + name;
                if (QFile::exists(src)) {
                    QFile::remove(dst);
                    if (QFile::copy(src, dst)) saved++;
                }
            }
            if (saved > 0)
                QMessageBox::information(this, "Backup Saved", "Clean copies saved to ./SandboxFiles/Backup!");
            else
                QMessageBox::warning(this, "Cannot Backup", "Unlock your files first before creating a clean backup.");
        });

        connect(restBkpBtn, &QPushButton::clicked, this, [this]() {
            int restored = 0;
            for (const QString &name : SAMPLES) {
                QString src = BACKUP + "/" + name;
                QString dst = SANDBOX + "/" + name;
                if (QFile::exists(src)) {
                    QFile::remove(dst + ".locked");
                    QFile::remove(dst);
                    if (QFile::copy(src, dst)) restored++;
                }
            }
            QFile::remove(SANDBOX + "/README_DECRYPT.txt");

            if (restored > 0)
                QMessageBox::information(this, "Restored from Backup", "Clean files restored from backup without needing decryption!");
            else
                QMessageBox::warning(this, "No Backup Found", "Click 'Create Clean Backup' first before running the simulation.");
        });

        // --- 07. ABOUT PROJECT ---
        QVBoxLayout *p7 = createPage("About Project", "Introduction to Cyber Security — 1st Semester Educational Project.");
        p7->addWidget(makeCard("CIA Triad & Ethical Safety",
            "• Availability & Integrity: Demonstrates how ransomware blocks access to data and how backups restore availability.\n"
            "• Safe Sandbox: Strictly restricted to ./SandboxFiles using C++ and Qt6."));
        p7->addStretch();
    }
};

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);
    MainWindow w;
    w.show();
    return app.exec();
}

#include "main.moc"
