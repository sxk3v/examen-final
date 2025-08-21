

#include <iostream>
#include <string>
#include <ctime>
using namespace std;





const int MAX_EMPLEADOS = 50;
const int MAX_PROYECTOS = 20;
const int MAX_ASIGNACIONES = 200;


// ========================== Clase Empleado ==========================
class Empleado {
public:
    int carnet;
    std::string nombre;
    int diaNac, mesNac, anioNac;
    std::string categoria;
    double salario;
    std::string direccion;
    std::string telefono;
    std::string correo;

    Empleado() {}
    void mostrar() const {
        std::cout << "Carnet: " << carnet << " | Nombre: " << nombre << " | Edad: " << calcularEdad()
                  << " | Categoria: " << categoria << " | Salario: " << salario << " | Direccion: " << direccion
                  << " | Telefono: " << telefono << " | Correo: " << correo << std::endl;
    }
    int calcularEdad() const {
        time_t t = time(nullptr);
        tm* now = localtime(&t);
        int edad = now->tm_year + 1900 - anioNac;
        if (mesNac > (now->tm_mon + 1) || (mesNac == (now->tm_mon + 1) && diaNac > now->tm_mday)) edad--;
        return edad;
    }
};

// ========================== Clase Proyecto ==========================
class Proyecto {
public:
    int codigo;
    std::string nombre;
    int diaIni, mesIni, anioIni;
    int diaFin, mesFin, anioFin;

    Proyecto() {}
    void mostrar() const {
        std::cout << "Codigo: " << codigo << " | Nombre: " << nombre << " | Fecha inicio: " << diaIni << "/" << mesIni << "/" << anioIni
                  << " | Fecha fin: " << diaFin << "/" << mesFin << "/" << anioFin << std::endl;
    }
};

// ========================== Clase Sistema ==========================
class Sistema {
private:
    Empleado empleados[MAX_EMPLEADOS];
    int totalEmpleados = 0;
    Proyecto proyectos[MAX_PROYECTOS];
    int totalProyectos = 0;
    int asignacionesEmpleadoProyecto[MAX_ASIGNACIONES][3]; // carnet, codigo, fecha (como int AAAAMMDD)
    int totalAsignaciones = 0;
    std::string correosRegistrados[MAX_EMPLEADOS];
    int totalCorreos = 0;
    std::string nombresProyectos[MAX_PROYECTOS];
    int totalNombresProy = 0;

    bool correoUnico(std::string correo) {
        for (int i = 0; i < totalCorreos; i++)
            if (correosRegistrados[i] == correo) return false;
        return true;
    }
    void registrarCorreo(std::string correo) {
        correosRegistrados[totalCorreos++] = correo;
    }
    bool nombreProyectoUnico(std::string nombre) {
        for (int i = 0; i < totalNombresProy; i++)
            if (nombresProyectos[i] == nombre) return false;
        return true;
    }
    void registrarNombreProyecto(std::string nombre) {
        nombresProyectos[totalNombresProy++] = nombre;
    }
    int buscarEmpleadoPorCarnet(int carnet) {
        for (int i = 0; i < totalEmpleados; i++)
            if (empleados[i].carnet == carnet) return i;
        return -1;
    }
    int buscarProyectoPorCodigo(int codigo) {
        for (int i = 0; i < totalProyectos; i++)
            if (proyectos[i].codigo == codigo) return i;
        return -1;
    }
    bool yaAsignado(int carnet, int codigo) {
        for (int i = 0; i < totalAsignaciones; i++)
            if (asignacionesEmpleadoProyecto[i][0] == carnet && asignacionesEmpleadoProyecto[i][1] == codigo)
                return true;
        return false;
    }
public:
    void agregarEmpleado() {
        if (totalEmpleados >= MAX_EMPLEADOS) {
            std::cout << "Limite de empleados alcanzado.\n";
            return;
        }
        Empleado e;
        std::cout << "Carnet: "; std::cin >> e.carnet; std::cin.ignore(1000,'\n');
        std::cout << "Nombre: "; getline(std::cin, e.nombre);
        std::cout << "Fecha nacimiento (D M A): "; std::cin >> e.diaNac >> e.mesNac >> e.anioNac; std::cin.ignore(1000,'\n');
        std::cout << "Categoria (Administrador/Operario/Peon): "; getline(std::cin, e.categoria);
        std::cout << "Salario: "; std::cin >> e.salario; std::cin.ignore(1000,'\n');
        std::cout << "Direccion: "; getline(std::cin, e.direccion);
        std::cout << "Telefono: "; getline(std::cin, e.telefono);
        std::cout << "Correo: "; getline(std::cin, e.correo);

        if (e.calcularEdad() < 18) {
            std::cout << "Error: El empleado debe ser mayor de edad.\n";
            return;
        }
        if (e.salario < 250000 || e.salario > 500000) e.salario = 250000;
        if (e.categoria != "Administrador" && e.categoria != "Operario" && e.categoria != "Peon") e.categoria = "Peon";
        if (e.direccion == "") e.direccion = "San Jose";
        if (!correoUnico(e.correo)) {
            std::cout << "Error: El correo ya existe.\n";
            return;
        }
        registrarCorreo(e.correo);
        empleados[totalEmpleados++] = e;
        std::cout << "Empleado registrado correctamente.\n";
    }

    void agregarProyecto() {
        if (totalProyectos >= MAX_PROYECTOS) {
            std::cout << "Limite de proyectos alcanzado.\n";
            return;
        }
        Proyecto p;
        std::cout << "Codigo: "; std::cin >> p.codigo; std::cin.ignore(1000,'\n');
        std::cout << "Nombre: "; getline(std::cin, p.nombre);
        std::cout << "Fecha inicio (D M A): "; std::cin >> p.diaIni >> p.mesIni >> p.anioIni; std::cin.ignore(1000,'\n');
        std::cout << "Fecha fin (D M A): "; std::cin >> p.diaFin >> p.mesFin >> p.anioFin; std::cin.ignore(1000,'\n');
        if (!nombreProyectoUnico(p.nombre)) {
            std::cout << "Error: El nombre del proyecto ya existe.\n";
            return;
        }
        registrarNombreProyecto(p.nombre);
        proyectos[totalProyectos++] = p;
        std::cout << "Proyecto registrado correctamente.\n";
    }

    void asignarEmpleadoAProyecto() {
        int carnet, codigo;
        std::cout << "Carnet empleado: "; std::cin >> carnet; std::cin.ignore(1000,'\n');
        std::cout << "Codigo proyecto: "; std::cin >> codigo; std::cin.ignore(1000,'\n');
        int iEmp = buscarEmpleadoPorCarnet(carnet);
        int iProy = buscarProyectoPorCodigo(codigo);
        if (iEmp == -1 || iProy == -1) {
            std::cout << "Empleado o proyecto no encontrado.\n";
            return;
        }
        if (yaAsignado(carnet, codigo)) {
            std::cout << "El empleado ya esta asignado a este proyecto.\n";
            return;
        }
        time_t t = time(nullptr);
        tm* now = localtime(&t);
        int fecha = (now->tm_year + 1900) * 10000 + (now->tm_mon + 1) * 100 + now->tm_mday;
        asignacionesEmpleadoProyecto[totalAsignaciones][0] = carnet;
        asignacionesEmpleadoProyecto[totalAsignaciones][1] = codigo;
        asignacionesEmpleadoProyecto[totalAsignaciones][2] = fecha;
        totalAsignaciones++;
        std::cout << "Asignacion realizada correctamente.\n";
    }

    void listarEmpleadosDeProyecto() {
        int codigo;
        std::cout << "Codigo proyecto: "; std::cin >> codigo; std::cin.ignore(1000,'\n');
        std::cout << "Empleados asignados al proyecto:\n";
        for (int i = 0; i < totalAsignaciones; i++) {
            if (asignacionesEmpleadoProyecto[i][1] == codigo) {
                int idx = buscarEmpleadoPorCarnet(asignacionesEmpleadoProyecto[i][0]);
                if (idx != -1) empleados[idx].mostrar();
            }
        }
    }

    void listarProyectosDeEmpleado() {
        int carnet;
        std::cout << "Carnet empleado: "; std::cin >> carnet; std::cin.ignore(1000,'\n');
        std::cout << "Proyectos asignados al empleado:\n";
        for (int i = 0; i < totalAsignaciones; i++) {
            if (asignacionesEmpleadoProyecto[i][0] == carnet) {
                int idx = buscarProyectoPorCodigo(asignacionesEmpleadoProyecto[i][1]);
                if (idx != -1) proyectos[idx].mostrar();
            }
        }
    }

    void mostrarEmpleados() {
        std::cout << "\n--- EMPLEADOS ---\n";
        for (int i = 0; i < totalEmpleados; i++) empleados[i].mostrar();
    }
    void mostrarProyectos() {
        std::cout << "\n--- PROYECTOS ---\n";
        for (int i = 0; i < totalProyectos; i++) proyectos[i].mostrar();
    }
    void menu() {
        int op;
        do {
            std::cout << "\n===== MENU =====\n";
            std::cout << "1. Agregar empleado\n2. Agregar proyecto\n3. Asignar empleado a proyecto\n4. Listar empleados de proyecto\n5. Listar proyectos de empleado\n6. Mostrar empleados\n7. Mostrar proyectos\n8. Salir\n";
            std::cin >> op; std::cin.ignore(1000,'\n');
            switch(op) {
                case 1: agregarEmpleado(); break;
                case 2: agregarProyecto(); break;
                case 3: asignarEmpleadoAProyecto(); break;
                case 4: listarEmpleadosDeProyecto(); break;
                case 5: listarProyectosDeEmpleado(); break;
                case 6: mostrarEmpleados(); break;
                case 7: mostrarProyectos(); break;
                case 8: std::cout << "Saliendo...\n"; break;
                default: std::cout << "Opcion invalida.\n";
            }
        } while(op != 8);
    }
};

// ========================== MAIN ==========================
int main() {
    Sistema s;
    s.menu();
    return 0;
}
