#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <fstream>
#include <string>
#include <ctime>
#include <vector>
using namespace std;

// ===== ESTRUCTURAS =====
struct Usuario {
    string nombre;
    string usuario;
    string contrasena;
    string direccion;
    string telefono;
    string rol; // "cliente" o "admin"
};

struct Envio {
    string usuario;
    string destino;
    double peso;
    double costo;
    string estado;     // "En transito", "Entregado", "Cancelado"
    string pago;       // "Efectivo", "Tarjeta", "Transferencia"
    string recorrido;  // "Centro -> Norte", "Centro -> Sur", etc.
};

// ===== VECTORES GLOBALES =====
vector<Usuario> usuarios;
vector<Envio> envios;

// ===== FUNCIONES UTILITARIAS =====
void guardarUsuarios() {
    ofstream file("usuarios.txt");
    for (auto& u : usuarios)
        file << u.nombre << "|" << u.usuario << "|" << u.contrasena << "|" << u.direccion << "|" << u.telefono << "|" << u.rol << "\n";
}

void cargarUsuarios() {
    usuarios.clear();
    ifstream file("usuarios.txt");
    if (!file) return;
    string line;
    while (getline(file, line)) {
        Usuario u;
        size_t pos = 0;
        int campo = 0;
        string temp;
        for (char c : line) {
            if (c == '|') {
                switch (campo) {
                case 0: u.nombre = temp; break;
                case 1: u.usuario = temp; break;
                case 2: u.contrasena = temp; break;
                case 3: u.direccion = temp; break;
                case 4: u.telefono = temp; break;
                }
                temp = "";
                campo++;
            }
            else temp += c;
        }
        u.rol = temp;
        usuarios.push_back(u);
    }
}

void guardarEnvios() {
    ofstream file("envios.txt");
    for (auto& e : envios)
        file << e.usuario << "|" << e.destino << "|" << e.peso << "|" << e.costo << "|" << e.estado << "|" << e.pago << "|" << e.recorrido << "\n";
}

void cargarEnvios() {
    envios.clear();
    ifstream file("envios.txt");
    if (!file) return;
    string line;
    while (getline(file, line)) {
        Envio e;
        int campo = 0;
        string temp;
        for (char c : line) {
            if (c == '|') {
                switch (campo) {
                case 0: e.usuario = temp; break;
                case 1: e.destino = temp; break;
                case 2: e.peso = stod(temp); break;
                case 3: e.costo = stod(temp); break;
                case 4: e.estado = temp; break;
                case 5: e.pago = temp; break;
                }
                temp = "";
                campo++;
            }
            else temp += c;
        }
        e.recorrido = temp;
        envios.push_back(e);
    }
}

// ===== FUNCIONES DE NEGOCIO =====
double calcularCosto(double peso) {
    time_t now = time(nullptr);
    tm local;
    localtime_s(&local, &now);
    int hora = local.tm_hour;

    double tarifa = 5.0; // Q5 por libra
    double costo = peso * tarifa;
    if (hora < 8 || hora >= 18) costo *= 2; // fuera de horario duplica
    return costo;
}

// ===== FUNCIONES CLIENTE =====
void registrarEnvio(string usuario) {
    Envio e;
    e.usuario = usuario;
    cout << "\n--- REGISTRO DE NUEVO ENVIO ---\n";
    cin.ignore();
    cout << "Destino: ";
    getline(cin, e.destino);
    cout << "Peso (libras): ";
    cin >> e.peso;
    cin.ignore();

    cout << "Forma de pago (Efectivo/Tarjeta/Transferencia): ";
    getline(cin, e.pago);
    cout << "Recorrido (ej. Centro -> Norte): ";
    getline(cin, e.recorrido);

    e.costo = calcularCosto(e.peso);
    e.estado = "En transito";

    envios.push_back(e);
    guardarEnvios();
    cout << "Envio registrado correctamente. Costo: Q" << e.costo << "\n";
}

void verMisEnvios(string usuario) {
    cout << "\n--- MIS ENVIOS ---\n";
    bool encontrado = false;
    for (auto& e : envios) {
        if (e.usuario == usuario) {
            cout << "Destino: " << e.destino
                << " | Peso: " << e.peso << " lbs"
                << " | Costo: Q" << e.costo
                << " | Pago: " << e.pago
                << " | Estado: " << e.estado
                << " | Recorrido: " << e.recorrido << "\n";
            encontrado = true;
        }
    }
    if (!encontrado)
        cout << "No tienes envios registrados.\n";
}

void cancelarEnvio(string usuario) {
    cout << "\n--- CANCELAR ENVIO ---\n";
    string destino;
    cin.ignore();
    cout << "Ingrese el destino del envio a cancelar: ";
    getline(cin, destino);
    bool cancelado = false;
    for (auto& e : envios) {
        if (e.usuario == usuario && e.destino == destino && e.estado == "En transito") {
            e.estado = "Cancelado";
            guardarEnvios();
            cancelado = true;
            cout << "Envio cancelado exitosamente.\n";
            break;
        }
    }
    if (!cancelado)
        cout << "No se encontro un envio activo con ese destino.\n";
}

void menuCliente(Usuario& u) {
    int op;
    do {
        cout << "\n=== MENU CLIENTE ===\n";
        cout << "1. Registrar nuevo envio\n";
        cout << "2. Ver mis envios\n";
        cout << "3. Cancelar un envio\n";
        cout << "4. Salir\n";
        cout << "Seleccione opcion: ";
        cin >> op;

        switch (op) {
        case 1: registrarEnvio(u.usuario); break;
        case 2: verMisEnvios(u.usuario); break;
        case 3: cancelarEnvio(u.usuario); break;
        case 4: cout << "Cerrando sesion...\n"; break;
        default: cout << "Opcion invalida\n";
        }
    } while (op != 4);
}

// ===== FUNCIONES ADMIN =====
void verEnviosAdmin() {
    cout << "\n--- TODOS LOS ENVIOS ---\n";
    for (auto& e : envios) {
        cout << "Cliente: " << e.usuario
            << " | Destino: " << e.destino
            << " | Peso: " << e.peso
            << " | Costo: Q" << e.costo
            << " | Pago: " << e.pago
            << " | Estado: " << e.estado
            << " | Recorrido: " << e.recorrido << "\n";
    }
}

void cambiarEstado() {
    string cliente;
    cout << "Ingrese usuario del cliente: ";
    cin >> cliente;
    bool encontrado = false;
    for (auto& e : envios) {
        if (e.usuario == cliente) {
            cout << "Cambio de estado para envio a " << e.destino << " (actual: " << e.estado << "): ";
            cin.ignore();
            getline(cin, e.estado);
            encontrado = true;
        }
    }
    if (encontrado) {
        guardarEnvios();
        cout << "Estados actualizados.\n";
    }
    else {
        cout << "No se encontraron envios para ese usuario.\n";
    }
}

void menuAdmin(Usuario& u) {
    int op;
    do {
        cout << "\n=== MENU ADMIN ===\n";
        cout << "1. Ver todos los envios\n";
        cout << "2. Cambiar estado de envio\n";
        cout << "3. Salir\n";
        cout << "Seleccione opcion: ";
        cin >> op;

        switch (op) {
        case 1: verEnviosAdmin(); break;
        case 2: cambiarEstado(); break;
        case 3: cout << "Saliendo del panel admin...\n"; break;
        default: cout << "Opcion invalida.\n";
        }
    } while (op != 3);
}

// ===== REGISTRO E INICIO DE SESION =====
void registrarUsuario() {
    Usuario u;
    cout << "\n--- REGISTRO DE USUARIO ---\n";
    cin.ignore();
    cout << "Nombre completo: "; getline(cin, u.nombre);
    cout << "Usuario: "; getline(cin, u.usuario);
    cout << "Contrasena: "; getline(cin, u.contrasena);
    cout << "Direccion: "; getline(cin, u.direccion);
    cout << "Telefono: "; getline(cin, u.telefono);
    cout << "Rol (admin/cliente): "; getline(cin, u.rol);
    usuarios.push_back(u);
    guardarUsuarios();
    cout << "Usuario registrado correctamente.\n";
}

Usuario* login() {
    string user, pass;
    cout << "\n--- INICIO DE SESION ---\n";
    cout << "Usuario: ";
    cin >> user;
    cout << "Contrasena: ";
    cin >> pass;

    for (auto& u : usuarios)
        if (u.usuario == user && u.contrasena == pass)
            return &u;

    cout << "Usuario o contrasena incorrectos.\n";
    return nullptr;
}

// ===== PROGRAMA PRINCIPAL =====
int main() {
    cargarUsuarios();
    cargarEnvios();

    int op;
    do {
        cout << "\n=== SISTEMA DE ENVIOS GARANTIZADOS ===\n";
        cout << "1. Registrarse\n";
        cout << "2. Iniciar sesion\n";
        cout << "3. Salir\n";
        cout << "Seleccione opcion: ";
        cin >> op;

        if (op == 1) registrarUsuario();
        else if (op == 2) {
            Usuario* u = login();
            if (u) {
                if (u->rol == "admin") menuAdmin(*u);
                else menuCliente(*u);
            }
        }
        else if (op == 3) cout << "Gracias por usar Envios Garantizados.\n";
        else cout << "Opcion invalida.\n";
    } while (op != 3);

    return 0;
}
