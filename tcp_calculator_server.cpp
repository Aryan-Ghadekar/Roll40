// Assignment 11: TCP Calculator - Server
// a) Arithmetic   : "<a> <op> <b>"   e.g. 10 + 5   (op: + - * / % ^)
// b) Trigonometry : "<func> <angle>" e.g. sin 30   (sin cos tan asin acos atan, angles in degrees;
//                                                   also sqrt, log (base 10), ln)
#include <iostream>
#include <sstream>
#include <string>
#include <cmath>
#include <winsock2.h>

using namespace std;

const double PI = 3.14159265358979323846;

string calculate(const string &req)
{
    istringstream iss(req);
    ostringstream out;
    out.precision(10);

    double a, b;
    char op;

    // Arithmetic: a op b
    if (iss >> a)
    {
        if (!(iss >> op >> b))
            return "Error: use  <a> <op> <b>";

        switch (op)
        {
        case '+': out << a + b; break;
        case '-': out << a - b; break;
        case '*': out << a * b; break;
        case '/':
            if (b == 0)
                return "Error: division by zero";
            out << a / b;
            break;
        case '%':
            if ((long long)b == 0)
                return "Error: modulo by zero";
            out << (long long)a % (long long)b;
            break;
        case '^': out << pow(a, b); break;
        default: return string("Error: unknown operator ") + op;
        }
        return out.str();
    }

    // Trigonometry / functions: func x
    iss.clear();
    iss.str(req);

    string func;
    if (!(iss >> func >> a))
        return "Error: invalid request";

    if (func == "sin")
        out << sin(a * PI / 180);
    else if (func == "cos")
        out << cos(a * PI / 180);
    else if (func == "tan")
    {
        if (fmod(fabs(a), 180) == 90)
            return "Error: tan is undefined";
        out << tan(a * PI / 180);
    }
    else if (func == "asin" || func == "acos")
    {
        if (a < -1 || a > 1)
            return "Error: input must be between -1 and 1";
        out << (func == "asin" ? asin(a) : acos(a)) * 180 / PI;
    }
    else if (func == "atan")
        out << atan(a) * 180 / PI;
    else if (func == "sqrt")
    {
        if (a < 0)
            return "Error: negative input";
        out << sqrt(a);
    }
    else if (func == "log" || func == "ln")
    {
        if (a <= 0)
            return "Error: input must be positive";
        out << (func == "log" ? log10(a) : log(a));
    }
    else
        return "Error: unknown function " + func;

    return out.str();
}

int main()
{
    WSADATA wsa;
    if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0)
    {
        cout << "Winsock initialization failed";
        return 1;
    }

    SOCKET server_socket = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in server_addr{};
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(9900);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    if (bind(server_socket, (sockaddr *)&server_addr, sizeof(server_addr)) == SOCKET_ERROR)
    {
        cout << "Bind failed: " << WSAGetLastError();
        closesocket(server_socket);
        WSACleanup();
        return 1;
    }

    listen(server_socket, 5);
    cout << "Calculator Server waiting for client...." << endl;

    SOCKET client_socket = accept(server_socket, NULL, NULL);
    cout << "Client Connected!" << endl;

    char buffer[1024];

    while (true)
    {
        int n = recv(client_socket, buffer, sizeof(buffer) - 1, 0);

        if (n <= 0)
            break;

        buffer[n] = '\0';
        string req = buffer;
        string reply = calculate(req);

        cout << "Request: " << req << "  ->  " << reply << endl;
        send(client_socket, reply.c_str(), (int)reply.size(), 0);
    }

    cout << "Client disconnected" << endl;

    closesocket(client_socket);
    closesocket(server_socket);
    WSACleanup();
    return 0;
}
