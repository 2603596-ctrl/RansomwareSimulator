#include <QApplication>
#include <QWidget>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>
#include <QMessageBox>
#include <Qt>

#include <fstream>
#include <string>
#include <filesystem>

namespace fs = std::filesystem;
using namespace std;

const string SANDBOX = "./SandboxFiles";
const char KEY = 'K';

void xorFile(const string &inPath, const string &outPath) {
    ifstream in(inPath, ios::binary);
    string data((istreambuf_iterator<char>(in)), istreambuf_iterator<char>());
    in.close();

    for (size_t i = 0; i < data.size(); i++) {
        data[i] ^= KEY;
    }

    ofstream out(outPath, ios::binary);
    out.write(data.c_str(), data.size());
    out.close();
}

void initSandbox() {
    if (!fs::exists(SANDBOX)) {
        fs::create_directory(SANDBOX);
    }
    if (!fs::exists(SANDBOX + "/notes.txt") && !fs::exists(SANDBOX + "/notes.txt.locked")) {
        ofstream f1(SANDBOX + "/notes.txt");
        f1 << "Cyber Security Semester 1 Project Notes\n";
        f1.close();

        ofstream f2(SANDBOX + "/grades.txt");
        f2 << "Intro to Cyber Security: A\n";
        f2.close();
    }
}

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    initSandbox();

    QWidget window;
    window.setWindowTitle("Ransomware Simulator");
    window.resize(500, 420);

    window.setStyleSheet(
        "QWidget { background-color: #071426; }"
        "QLabel { color: #00D9FF; font-size: 24px; font-weight: bold; padding: 15px; }"
        "QPushButton { background-color: #123456; color: white; font-size: 16px; padding: 14px; border-radius: 8px; }"
        "QPushButton:hover { background-color: #1c4e80; }"
    );

    QLabel *title = new QLabel("RANSOMWARE SIMULATOR");
    title->setAlignment(Qt::AlignCenter);

    QPushButton *simulation = new QPushButton("Ransomware Simulation");
    QPushButton *awareness = new QPushButton("Awareness");
    QPushButton *prevention = new QPushButton("Prevention");
    QPushButton *backup = new QPushButton("Backup and Recovery");
    QPushButton *decrypt = new QPushButton("Decrypt Simulation");

    QVBoxLayout *layout = new QVBoxLayout(&window);
    layout->addWidget(title);
    layout->addWidget(simulation);
    layout->addWidget(awareness);
    layout->addWidget(prevention);
    layout->addWidget(backup);
    layout->addWidget(decrypt);

    QObject::connect(simulation, &QPushButton::clicked, [&window]() {
        initSandbox();
        int lockedCount = 0;
        for (const auto &entry : fs::directory_iterator(SANDBOX)) {
            string p = entry.path().string();
            if (entry.path().filename() != "README_DECRYPT.txt" && entry.path().extension() != ".locked") {
                xorFile(p, p + ".locked");
                fs::remove(p);
                lockedCount++;
            }
        }
        ofstream note(SANDBOX + "/README_DECRYPT.txt");
        note << "SIMULATION ONLY: Your sandbox files are locked.\nClick 'Decrypt Simulation' to restore them.\n";
        note.close();

        QMessageBox warning(&window);
        warning.setWindowTitle("SECURITY ALERT");
        warning.setIcon(QMessageBox::Warning);
        warning.setText(
            "<h2 style='color:red;'>⚠ RANSOMWARE SIMULATION</h2>"
            "<h3>Your files appear to be locked!</h3>"
            "<p><b>" + QString::number(lockedCount) + " test files</b> in <code>./SandboxFiles</code> were XOR-encrypted.</p>"
            "<p><b>No real system files have been accessed or encrypted.</b></p>"
            "<p>Your system is safe.</p>"
        );
        warning.setInformativeText(
            "This demonstration shows how a ransomware warning "
            "may appear to a computer user."
        );
        warning.setStandardButtons(QMessageBox::Ok);
        warning.exec();
    });

    QObject::connect(awareness, &QPushButton::clicked, [&window]() {
        QMessageBox::information(&window, "Awareness", "Do not click unknown links or open suspicious email attachments!");
    });

    QObject::connect(prevention, &QPushButton::clicked, [&window]() {
        QMessageBox::information(&window, "Prevention", "Use strong passwords, enable antivirus, and keep your system updated!");
    });

    QObject::connect(backup, &QPushButton::clicked, [&window]() {
        QMessageBox::information(&window, "Backup and Recovery", "Keep regular offline backups to recover safely without paying!");
    });

    QObject::connect(decrypt, &QPushButton::clicked, [&window]() {
        int restoredCount = 0;
        if (fs::exists(SANDBOX)) {
            for (const auto &entry : fs::directory_iterator(SANDBOX)) {
                string p = entry.path().string();
                if (entry.path().extension() == ".locked") {
                    string orig = p.substr(0, p.size() - 7);
                    xorFile(p, orig);
                    fs::remove(p);
                    restoredCount++;
                }
            }
            if (fs::exists(SANDBOX + "/README_DECRYPT.txt")) {
                fs::remove(SANDBOX + "/README_DECRYPT.txt");
            }
        }
        QMessageBox::information(
            &window,
            "Decrypt Simulation",
            "Fictional recovery complete!\n\n" + QString::number(restoredCount) + " sandbox files were decrypted and restored."
        );
    });

    window.show();
    return app.exec();
}
