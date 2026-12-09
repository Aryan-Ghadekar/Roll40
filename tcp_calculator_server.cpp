// TCP Calculator - Server
// Request formats:  "10 + 5"  (+ - * / %)   or   "sin 30" (sin cos tan, degrees)
#include <iostream>
#include <sstream>
#include <string>
#include <cmath>
#include <winsock2.h>

using namespace std;

string calculate(string req)
{
    istringstream in(req);
    ostringstream out;
    double a, b, rad;
    char op;
    string f;

    if (in >> a >> op >> b) // arithmetic: a op b
    {
        if (op == '+') out << a + b;
        else if (op == '-') out << a - b;
        else if (op == '*') out << a * b;
        else if (op == '/' && b != 0) out << a / b;
        else if (op == '%' && (int)b != 0) out << (int)a % (int)b;
        else return "Error";
    }
    else // trigonometry: func angle
    {
        in.clear();
        in.str(req);
        in >> f >> a;
        rad = a * 3.14159265 / 180;

        if (f == "sin") out << sin(rad);
        else if (f == "cos") out << cos(rad);
        else if (f == "tan") out << tan(rad);
        else return "Error";
    }
    return out.str();
}

int main()
{
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET server_socket = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(9900);
    addr.sin_addr.s_addr = INADDR_ANY;

    bind(server_socket, (sockaddr *)&addr, sizeof(addr));
    listen(server_socket, 5);
    cout << "Waiting for client..." << endl;

    SOCKET client_socket = accept(server_socket, NULL, NULL);
    cout << "Client connected" << endl;

    char buffer[1024];
    int n;
    while ((n = recv(client_socket, buffer, sizeof(buffer) - 1, 0)) > 0)
    {
        buffer[n] = '\0';
        string reply = calculate(buffer);
        cout << buffer << " = " << reply << endl;
        send(client_socket, reply.c_str(), (int)reply.size(), 0);
    }

    closesocket(client_socket);
    closesocket(server_socket);
    WSACleanup();
    return 0;
}
