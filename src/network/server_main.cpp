#include <QCoreApplication>
#include "server.hpp"
#include <QDebug>

int main(int argc, char *argv[])
{
    QCoreApplication a(argc, argv);

    Server server;
    if (server.listen(QHostAddress::Any, 12345)) {
        qDebug() << "Server started on port 12345!";
    } else {
        qDebug() << "Failed to start server!";
        return 1;
    }

    return a.exec();
}
