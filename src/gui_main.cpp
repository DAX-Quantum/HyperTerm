#include <QApplication>
#include <QWidget>
#include <QLabel>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QPlainTextEdit>
#include <QLineEdit>
#include <QSocketNotifier>
#include <QKeyEvent>
#include <QResizeEvent>
#include <QTextCursor>
#include <QFont>
#include <QStringList>

#include <pty.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include <sys/wait.h>
#include <signal.h>
#include <cerrno>
#include <cstdlib>

// --------------------------------------------------
// Terminal display widget
// --------------------------------------------------

class TerminalDisplay : public QPlainTextEdit
{
private:
    int master_fd = -1;

public:
    explicit TerminalDisplay(QWidget *parent = nullptr)
        : QPlainTextEdit(parent)
    {
        QFont font("Monospace");
        font.setStyleHint(QFont::TypeWriter);
        font.setPointSize(11);

        setFont(font);
        setReadOnly(true);
        setUndoRedoEnabled(false);
        setMaximumBlockCount(10000);

        setStyleSheet(
            "QPlainTextEdit {"
            "background-color: #101820;"
            "color: #D6DEEB;"
            "border: none;"
            "padding: 10px;"
            "selection-background-color: #264F78;"
            "}"
        );
    }

    void setMasterFd(int fd)
    {
        master_fd = fd;
        updateTerminalSize();
    }

    void updateTerminalSize()
    {
        if (master_fd < 0)
            return;

        int charWidth =
            fontMetrics().horizontalAdvance('M');

        int lineHeight =
            fontMetrics().lineSpacing();

        if (charWidth <= 0 || lineHeight <= 0)
            return;

        struct winsize size {};

        size.ws_col =
            viewport()->width() / charWidth;

        size.ws_row =
            viewport()->height() / lineHeight;

        ioctl(master_fd, TIOCSWINSZ, &size);
    }

protected:
    void resizeEvent(QResizeEvent *event) override
    {
        QPlainTextEdit::resizeEvent(event);
        updateTerminalSize();
    }
};

// --------------------------------------------------
// Terminal input widget
// --------------------------------------------------

class TerminalInput : public QLineEdit
{
private:
    QStringList history;
    int historyIndex = 0;
    TerminalDisplay *terminal;

public:
    explicit TerminalInput(TerminalDisplay *display)
        : terminal(display)
    {
        setPlaceholderText("Enter a Linux command...");

        setStyleSheet(
            "QLineEdit {"
            "background-color: #202938;"
            "color: white;"
            "font-family: monospace;"
            "font-size: 14px;"
            "padding: 10px;"
            "border: 1px solid #61AFEF;"
            "}"
        );
    }

    void rememberCommand(const QString &command)
    {
        if (history.isEmpty() || history.last() != command)
            history.append(command);

        historyIndex = history.size();
    }

protected:
    void keyPressEvent(QKeyEvent *event) override
    {
        if (event->key() == Qt::Key_Up)
        {
            if (historyIndex > 0)
            {
                historyIndex--;
                setText(history[historyIndex]);
            }

            return;
        }

        if (event->key() == Qt::Key_Down)
        {
            if (historyIndex < history.size())
                historyIndex++;

            if (historyIndex == history.size())
                clear();
            else
                setText(history[historyIndex]);

            return;
        }

        if (event->key() == Qt::Key_L &&
            event->modifiers() == Qt::ControlModifier)
        {
            terminal->clear();
            return;
        }

        QLineEdit::keyPressEvent(event);
    }
};
// --------------------------------------------------
// Main application
// --------------------------------------------------

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    // ---------------- Window ----------------

    QWidget window;

    window.setWindowTitle("HyperTerm");
    window.resize(950, 600);

    window.setStyleSheet(
        "QWidget {"
        "background-color: #151D29;"
        "}"
    );

    QVBoxLayout *mainLayout =
        new QVBoxLayout(&window);

    mainLayout->setContentsMargins(12, 12, 12, 12);
    mainLayout->setSpacing(10);

    // ---------------- Header ----------------

    QHBoxLayout *headerLayout =
        new QHBoxLayout();

    QLabel *title =
        new QLabel("HYPERTERM");

    title->setStyleSheet(
        "color: #61AFEF;"
        "font-size: 23px;"
        "font-weight: bold;"
        "padding: 8px;"
    );

    QLabel *subtitle =
        new QLabel("LINUX TERMINAL");

    subtitle->setStyleSheet(
        "color: #8B949E;"
        "font-size: 11px;"
        "padding: 8px;"
    );

    headerLayout->addWidget(title);
    headerLayout->addStretch();
    headerLayout->addWidget(subtitle);

    // ---------------- Terminal display ----------------

    TerminalDisplay *terminal =
        new TerminalDisplay();

    terminal->appendPlainText(
        "Welcome to HyperTerm!"
    );

    terminal->appendPlainText(
        "Initializing Linux shell..."
    );

    // ---------------- Input ----------------

    TerminalInput *input =
        new TerminalInput(terminal);

    // ---------------- PTY creation ----------------

    int master_fd = -1;

    pid_t pid = forkpty(
        &master_fd,
        nullptr,
        nullptr,
        nullptr
    );

    if (pid < 0)
    {
        terminal->appendPlainText(
            "ERROR: Unable to create PTY."
        );

        window.show();

        return 1;
    }

    // Child process
    if (pid == 0)
    {
        setenv("PS1", "hyperterm$ ", 1);
        setenv("TERM", "xterm-256color", 1);

        execl(
            "/bin/bash",
            "bash",
            "--noprofile",
            "--norc",
            "-i",
            nullptr
        );

        _exit(127);
    }

    // ---------------- Parent process ----------------

    terminal->setMasterFd(master_fd);

    QSocketNotifier *notifier =
        new QSocketNotifier(
            master_fd,
            QSocketNotifier::Read,
            &window
        );

    // Receive shell output
    QObject::connect(
        notifier,
        &QSocketNotifier::activated,
        [&]()
        {
            char buffer[4096];

            ssize_t bytes = read(
                master_fd,
                buffer,
                sizeof(buffer)
            );

            if (bytes > 0)
            {
                terminal->moveCursor(QTextCursor::End);

                terminal->insertPlainText(
                    QString::fromLocal8Bit(buffer, bytes)
                );

                terminal->ensureCursorVisible();
            }
            else if (bytes < 0 && errno == EINTR)
            {
                return;
            }
            else
            {
                notifier->setEnabled(false);
            }
        }
    );

    // ---------------- Send commands to Bash ----------------

    QObject::connect(
        input,
        &QLineEdit::returnPressed,
        [&]()
        {
            QString command = input->text();

            if (command.isEmpty())
                return;

            QByteArray data =
                command.toLocal8Bit();

            data.append('\n');

            ssize_t total = 0;

            while (total < data.size())
            {
                ssize_t written = write(
                    master_fd,
                    data.constData() + total,
                    data.size() - total
                );

                if (written < 0)
                {
                    if (errno == EINTR)
                        continue;

                    break;
                }

                if (written == 0)
                    break;

                total += written;
            }

            input->rememberCommand(command);
            input->clear();
        }
    );


    // ---------------- Assemble interface ----------------

    mainLayout->addLayout(headerLayout);
    mainLayout->addWidget(terminal, 1);
    mainLayout->addWidget(input);

    window.show();

    input->setFocus();

    // Send initial window dimensions after showing
    terminal->updateTerminalSize();

    // ---------------- Cleanup ----------------

    QObject::connect(
        &app,
        &QApplication::aboutToQuit,
        [&]()
        {
            notifier->setEnabled(false);

            // Ask the shell to terminate
            kill(pid, SIGHUP);

            close(master_fd);

            // Avoid blocking the GUI during shutdown
            waitpid(pid, nullptr, WNOHANG);
        }
    );

    return app.exec();
}




