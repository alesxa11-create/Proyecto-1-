#include <iostream>
#include <string>
#include <Windows.h>
#include <ctime>
#include <cstdlib>
#include <sstream>   // para ostringstream
#include <iomanip>   // para setw y setfill


using namespace std;

const int MAX = 10;

// -----------------------------
// Función auxiliar: int / string
// -----------------------------
string intToStr(int n) {
    ostringstream ss;
    ss << n;
    return ss.str();
}

// -----------------------------
// FUNCIONES: GOTOXY, FECHA, HORA
// -----------------------------
void gotoxy(int x, int y) {
    COORD coord;
    coord.X = x;
    coord.Y = y;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
}

string obtenerFecha() {
    time_t t = time(0);
    tm *now = localtime(&t);
    return intToStr(now->tm_mday) + "/" + intToStr(now->tm_mon + 1) + "/" + intToStr(now->tm_year + 1900);
}

string obtenerHora() {
    time_t t = time(0);
    tm *now = localtime(&t);
    string minuto = (now->tm_min < 10 ? "0" + intToStr(now->tm_min) : intToStr(now->tm_min));
    return intToStr(now->tm_hour) + ":" + minuto;
}

// -----------------------------
// VECTORES 
// -----------------------------
int numeroPago[MAX];
string fechaPago[MAX];
string horaPago[MAX];
string cedula[MAX];
string nombreCompleto[MAX];
int numCaja[MAX];
int tipoServicio[MAX];
string numeroFactura[MAX];
float montoPagar[MAX];
float montoComision[MAX];
float montoDeducido[MAX];
float montoCliente[MAX];
float vuelto[MAX];
int contadorFactura = 1;


int contador = 0;

// -----------------------------
// Calcular comisión
// -----------------------------
float calcularComision(int tipo, float monto) {
    switch (tipo) {
    case 1: return monto * 0.04f;
    case 2: return monto * 0.055f;
    case 3: return monto * 0.065f;
    default: return 0.0f;
    }
}

// Generar número de factura aleatorio
string generarNumeroFacturaCorrelativo() {
    ostringstream ss;
    ss << "PAGO-" << setw(5) << setfill('0') << contadorFactura;
    contadorFactura++;
    return ss.str();
}


// -----------------------------
// Dibujar cuadro ASCII
// -----------------------------
void dibujarCaja(int x, int y, int ancho, int alto, const string& titulo) {
    gotoxy(x, y); cout << "+";
    for (int i = 0; i < ancho - 2; i++) cout << "-";
    cout << "+";

    for (int j = 1; j < alto - 1; j++) {
        gotoxy(x, y + j); cout << "¦";
        gotoxy(x + ancho - 1, y + j); cout << "¦";
    }

    gotoxy(x, y + alto - 1); cout << "+";
    for (int i = 0; i < ancho - 2; i++) cout << "-";
    cout << "+";

    if (!titulo.empty()) {
        gotoxy(x + 2, y); cout << " " << titulo << " ";
    }
}

void pausaYRegresar() {
    gotoxy(5, 22); cout << "Presione una tecla para continuar...";
    system("pause>nul");
}

// -----------------------------
// Inicializar vectores
// -----------------------------
void inicializarVectores() {
    for (int i = 0; i < MAX; i++) {
        numeroPago[i] = 0;
        fechaPago[i] = "";
        horaPago[i] = "";
        cedula[i] = "";
        nombreCompleto[i] = "";
        numCaja[i] = 0;
        tipoServicio[i] = 0;
        numeroFactura[i] = "";
        montoPagar[i] = 0.0f;
        montoComision[i] = 0.0f;
        montoDeducido[i] = 0.0f;
        montoCliente[i] = 0.0f;
        vuelto[i] = 0.0f;
    }
    contador = 0;

    system("cls");
    dibujarCaja(5, 2, 70, 5, "AVISO");
    gotoxy(7, 4); cout << "Vectores inicializados correctamente.";
    pausaYRegresar();
}

// -----------------------------
// Realizar pagos 
// -----------------------------
void realizarPagos() {
    if (contador >= MAX) {
        system("cls");
        dibujarCaja(4, 2, 70, 5, "AVISO");
        gotoxy(6, 4); cout << "Vectores llenos. No se permiten más registros.";
        pausaYRegresar();
        return;
    }

    char opc = 'S';

    while ((opc == 'S' || opc == 's') && contador < MAX) {
        system("cls");
        dibujarCaja(2, 1, 86, 19, "REGISTRO DE PAGO");

        numeroPago[contador] = contador + 1;

        gotoxy(4, 3); cout << "Pago Nro: " << numeroPago[contador];

        fechaPago[contador] = obtenerFecha();
        horaPago[contador]  = obtenerHora();

        gotoxy(40, 3); cout << "Fecha: " << fechaPago[contador];
        gotoxy(60, 3); cout << "Hora: " << horaPago[contador];

        // Cédula
        gotoxy(4, 5); cout << "Cedula: ";
        gotoxy(20, 5); cin >> cedula[contador];

        // Nombre completo
        gotoxy(4, 7); cout << "Nombre completo: ";
        gotoxy(22, 7); cin.ignore();
        getline(cin, nombreCompleto[contador]);

        // Caja automática
        numCaja[contador] = rand() % 3 + 1;
        gotoxy(4, 9); cout << "Codigo de Caja asignado: ";
        gotoxy(30, 9); cout << numCaja[contador];

        // Tipo servicio
        gotoxy(4, 11); cout << "Tipo de servicio (1=Elec, 2=Tel, 3=Agua): ";
        gotoxy(50, 11); cin >> tipoServicio[contador];

        // Factura
        numeroFactura[contador] = generarNumeroFacturaCorrelativo();
        gotoxy(4, 13); cout << "Factura generada: " << numeroFactura[contador];



        // Monto
        gotoxy(48, 13); cout << "Monto a pagar:  ";
        gotoxy(64, 13); cin >> montoPagar[contador];

        montoComision[contador] = calcularComision(tipoServicio[contador], montoPagar[contador]);
        montoDeducido[contador] = montoPagar[contador] - montoComision[contador];

        // Monto cliente
        do {
            gotoxy(4, 15); cout << "Monto que entrega el cliente:   ";
            gotoxy(33, 15); cin >> montoCliente[contador];

            if (montoCliente[contador] < montoPagar[contador]) {
                gotoxy(4, 17);
                cout << "Error: monto insuficiente. Intente de nuevo.";
            }
        } while (montoCliente[contador] < montoPagar[contador]);

        vuelto[contador] = montoCliente[contador] - montoPagar[contador];

        // Resumen
        system("cls");
        dibujarCaja(2, 1, 86, 14, "RESUMEN DEL PAGO");

        gotoxy(4, 3); cout << "Pago Nro: " << numeroPago[contador];
        gotoxy(30,3); cout << "Fecha: " << fechaPago[contador] << "  Hora: " << horaPago[contador];

        gotoxy(4, 5); cout << "Cliente: " << nombreCompleto[contador];
        gotoxy(4, 6); cout << "Cedula: " << cedula[contador];
        gotoxy(4, 7); cout << "Caja: " << numCaja[contador] << "   Servicio: " << tipoServicio[contador];

        gotoxy(4, 9); cout << "Monto a pagar: " << montoPagar[contador];
        gotoxy(4, 10); cout << "Comisión: " << montoComision[contador];
        gotoxy(4, 11); cout << "Monto deducido: " << montoDeducido[contador];
        gotoxy(4, 12); cout << "Monto entregado:  " << montoCliente[contador];
        gotoxy(4, 13); cout << "Vuelto: " << vuelto[contador];

        contador++;

        gotoxy(4, 15); cout << "¿Registrar otro pago? (S/N): ";
        cin >> opc;
    }
}

// -----------------------------
// Consultar pago
// -----------------------------
void consultarPago() {
    system("cls");
    dibujarCaja(2,1,86,8,"CONSULTAR PAGO");

    gotoxy(4,3); cout << "Ingrese numero de pago a consultar: ";
    int nro;
    cin >> nro;

    for (int i = 0; i < contador; i++) {
        if (numeroPago[i] == nro) {
            system("cls");
            dibujarCaja(2,1,86,14,"DATOS DEL PAGO");

            gotoxy(4,3); cout << "Pago Nro: " << numeroPago[i];
            gotoxy(30,3); cout << "Fecha: " << fechaPago[i] << "  Hora: " << horaPago[i];

            gotoxy(4,5); cout << "Cliente: " << nombreCompleto[i];
            gotoxy(4,6); cout << "Cedula: " << cedula[i];
            gotoxy(4,7); cout << "Caja: " << numCaja[i] << "   Servicio: " << tipoServicio[i];

            gotoxy(4,9); cout << "Monto: " << montoPagar[i];
            gotoxy(4,10); cout << "Comision: " << montoComision[i];
            gotoxy(4,11); cout << "Monto deducido: " << montoDeducido[i];
            gotoxy(4,12); cout << "Entregado: " << montoCliente[i];
            gotoxy(4,13); cout << "Vuelto: " << vuelto[i];

            pausaYRegresar();
            return;
        }
    }

    system("cls");
    dibujarCaja(4,2,70,5,"AVISO");
    gotoxy(6,4); cout << "Pago no encontrado, vuelve a intentarlo.";
    pausaYRegresar();
}

// -----------------------------
// Modificar pago
// -----------------------------
void modificarPago() {
    system("cls");
    dibujarCaja(2,1,86,8,"MODIFICAR PAGO");

    gotoxy(4,3); cout << "Ingrese número de pago a modificar: ";
    int nro;
    cin >> nro;

    for (int i = 0; i < contador; i++) {
        if (numeroPago[i] == nro) {
            char opc;

            do {
                system("cls");
                dibujarCaja(2,1,86,16,"Modificar Campo");
                gotoxy(4,3); cout << "1. Monto a pagar";
                gotoxy(4,4); cout << "2. Tipo de servicio";
                gotoxy(4,5); cout << "3. Numero de factura";
                gotoxy(4,6); cout << "4. Nombre completo";
                gotoxy(4,7); cout << "5. Cedula";
                gotoxy(4,8); cout << "6. Regresar";

                gotoxy(4,10); cout << "Seleccione opcion: ";
                cin >> opc;

                switch (opc) {
                case '1':
                    gotoxy(4,12); cout << "Nuevo monto a pagar: ";
                    cin >> montoPagar[i];
                    montoComision[i] = calcularComision(tipoServicio[i], montoPagar[i]);
                    montoDeducido[i] = montoPagar[i] - montoComision[i];
                    pausaYRegresar();
                    break;

                case '2':
                    gotoxy(4,12); cout << "Nuevo tipo de servicio (1-3): ";
                    cin >> tipoServicio[i];
                    montoComision[i] = calcularComision(tipoServicio[i], montoPagar[i]);
                    montoDeducido[i] = montoPagar[i] - montoComision[i];
                    pausaYRegresar();
                    break;

                case '3':
                    gotoxy(4,12); cout << "Nuevo numero de factura: ";
                    cin >> numeroFactura[i];
                    pausaYRegresar();
                    break;

                case '4':
                    cin.ignore();
                    gotoxy(4,12); cout << "Nuevo nombre completo: ";
                    getline(cin, nombreCompleto[i]);
                    pausaYRegresar();
                    break;

                case '5':
                    gotoxy(4,12); cout << "Nueva cedula: ";
                    cin >> cedula[i];
                    pausaYRegresar();
                    break;
                }

            } while (opc != '6');

            return;
        }
    }

    system("cls");
    dibujarCaja(4,2,70,5,"AVISO");
    gotoxy(6,4); cout << "Dato no encontrado.";
    pausaYRegresar();
}

// -----------------------------
// Eliminar pago
// -----------------------------
void eliminarPago() {
    system("cls");
    dibujarCaja(2,1,86,8,"ELIMINAR PAGO");

    gotoxy(4,3); cout << "Ingrese numero de pago a eliminar: ";
    int nro;
    cin >> nro;

    for (int i = 0; i < contador; i++) {
        if (numeroPago[i] == nro) {
            system("cls");
            dibujarCaja(2,1,86,10, "CONFIRMAR ELIMINACION");
            gotoxy(4,3); cout << "Pago Nro: " << numeroPago[i] 
                              << " - Cliente: " << nombreCompleto[i];
            gotoxy(4,5); cout << "¿Seguro que desea eliminar? (S/N): ";

            char confirma;
            cin >> confirma;

            if (confirma == 'S' || confirma == 's') {
                for (int j = i; j < contador - 1; j++) {
                    numeroPago[j] = numeroPago[j+1];
                    fechaPago[j] = fechaPago[j+1];
                    horaPago[j] = horaPago[j+1];
                    cedula[j] = cedula[j+1];
                    nombreCompleto[j] = nombreCompleto[j+1];
                    numCaja[j] = numCaja[j+1];
                    tipoServicio[j] = tipoServicio[j+1];
                    numeroFactura[j] = numeroFactura[j+1];
                    montoPagar[j] = montoPagar[j+1];
                    montoComision[j] = montoComision[j+1];
                    montoDeducido[j] = montoDeducido[j+1];
                    montoCliente[j] = montoCliente[j+1];
                    vuelto[j] = vuelto[j+1];
                }
                contador--;

                system("cls");
                dibujarCaja(4,2,70,5,"AVISO");
                gotoxy(6,4); cout << "La información fue eliminada con exito.";
                pausaYRegresar();
            }
            return;
        }
    }

    system("cls");
    dibujarCaja(4,2,70,5,"AVISO");
    gotoxy(6,4); cout << "Pago no registrado.";
    pausaYRegresar();
}

// -----------------------------
// Reportes
// -----------------------------
void reporteTodosLosPagos() {
    system("cls");
    dibujarCaja(2,1,86,20,"REPORTE - TODOS LOS PAGOS");

    if (contador == 0) {
        gotoxy(4,4); cout << "No hay pagos registrados.";
        pausaYRegresar();
        return;
    }

    gotoxy(4,3); cout << "Nro | Fecha | Hora | Caja | Servicio | Cliente | Monto";

    int y = 4;
    for (int i = 0; i < contador; i++) {
        gotoxy(4, y++);
        cout << numeroPago[i] << " | " << fechaPago[i] << " | "
             << horaPago[i] << " | " << numCaja[i] << " | "
             << tipoServicio[i] << " | " << nombreCompleto[i]
             << " | " << montoPagar[i];

        if (y > 18) {
            pausaYRegresar();
            system("cls");
            dibujarCaja(2,1,86,20,"REPORTE - PAGOS (continuación)");
            gotoxy(4,3); cout << "Nro | Fecha | Hora | Caja | Servicio | Cliente | Monto";
            y = 4;
        }
    }

    pausaYRegresar();
}

void reportePorTipoServicio() {
    system("cls");
    dibujarCaja(2,1,86,8,"REPORTE - POR TIPO SERVICIO");

    gotoxy(4,3); cout << "Ingrese tipo (1=Elec,2=Tel,3=Agua): ";
    int t;
    cin >> t;

    system("cls");
    dibujarCaja(2,1,86,20,"REPORTE POR TIPO");

    int y = 4;
    for (int i = 0; i < contador; i++) {
        if (tipoServicio[i] == t) {
            gotoxy(4, y++);
            cout << numeroPago[i] << " | "
                 << nombreCompleto[i] << " | Monto: " << montoPagar[i];
        }
    }

    pausaYRegresar();
}

void reportePorCaja() {
    system("cls");
    dibujarCaja(2,1,86,8,"REPORTE - POR CAJA");

    gotoxy(4,3); cout << "Ingrese caja (1-3): ";
    int cx;
    cin >> cx;

    system("cls");
    dibujarCaja(2,1,86,20,"REPORTE POR CAJA");

    int y = 4;
    for (int i = 0; i < contador; i++) {
        if (numCaja[i] == cx) {
            gotoxy(4, y++);
            cout << numeroPago[i] << " | "
                 << nombreCompleto[i] << " | Monto: " << montoPagar[i];
        }
    }

    pausaYRegresar();
}

void reporteComisiones() {
    system("cls");
    dibujarCaja(2,1,86,12,"REPORTE - COMISIONES");

    float com1 = 0, com2 = 0, com3 = 0;
    int c1 = 0, c2 = 0, c3 = 0;

    for (int i = 0; i < contador; i++) {
        if (tipoServicio[i] == 1) { com1 += montoComision[i]; c1++; }
        if (tipoServicio[i] == 2) { com2 += montoComision[i]; c2++; }
        if (tipoServicio[i] == 3) { com3 += montoComision[i]; c3++; }
    }

    gotoxy(4,4); cout << "Electricidad | Transacciones: " << c1 << " | Total comision: " << com1;
    gotoxy(4,5); cout << "Telefono     | Transacciones: " << c2 << " | Total comision: " << com2;
    gotoxy(4,6); cout << "Agua         | Transacciones: " << c3 << " | Total comision: " << com3;

    pausaYRegresar();
}

// -----------------------------
// Submenú de reportes
// -----------------------------
void submenuReportes() {
    char opc;

    do {
        system("cls");
        dibujarCaja(2,1,86,12,"SUBMENU REPORTES");

        gotoxy(4,3); cout << "1. Ver todos los pagos";
        gotoxy(4,4); cout << "2. Ver pagos por tipo de servicio";
        gotoxy(4,5); cout << "3. Ver pagos por caja";
        gotoxy(4,6); cout << "4. Ver comisiones";
        gotoxy(4,7); cout << "5. Regresar";

        gotoxy(4,9); cout << "Opcion: ";
        cin >> opc;

        switch (opc) {
        case '1': reporteTodosLosPagos(); break;
        case '2': reportePorTipoServicio(); break;
        case '3': reportePorCaja(); break;
        case '4': reporteComisiones(); break;
        case '5': break;
        default: pausaYRegresar(); break;
        }
    } while (opc != '5');
}

void submenuVerpagos() {
    char opc;

    do {
        system("cls");
        dibujarCaja(2,1,86,12,"SUBMENÚ - VER PAGOS");

        
        gotoxy(4,4); cout << "1. Consultar pago";
        gotoxy(4,5); cout << "2. Modificar pago";
        gotoxy(4,6); cout << "3. Eliminar pago";
        gotoxy(4,7); cout << "4. Regresar";

        gotoxy(4,9); cout << "Seleccione opcion: ";
        cin >> opc;

        switch (opc) {
            case '1': consultarPago(); break;
            case '2': modificarPago(); break;
            case '3': eliminarPago(); break;
            case '4': break;

            default:
                gotoxy(4,11); cout << "Opcion invalida.";
                pausaYRegresar();
        }

    } while (opc != '4');   // ? ESTA LÍNEA ES OBLIGATORIA
}


// -----------------------------
// MAIN – Menú principal
// -----------------------------
int main() {
    srand((unsigned)time(0));
    char opc;

    do {
        system("cls");
        dibujarCaja(2,1,86,12,"MENU PRINCIPAL");

        gotoxy(4,3); cout << "1. Inicializar Vectores";
        gotoxy(4,4); cout << "2. Realizar Pagos";
        gotoxy(4,5); cout << "3. Ver Pagos(Submenu)";
        gotoxy(4,6); cout << "4. Submenu Reportes";
        gotoxy(4,7); cout << "5. Salir";

        gotoxy(4,9); cout << "Seleccione opcion: ";
        cin >> opc;

        switch (opc) {
            case '1': inicializarVectores(); 
                      break;

            case '2': realizarPagos(); 
                      break;

            case '3': submenuVerpagos (); 
                      break;

            case '4': submenuReportes(); 
                      break;

            case '5': 
                system("cls"); 
                gotoxy(4,6); cout << "Muchas gracias por visitarnos"; 
                break;

            default:
                pausaYRegresar();
                break;
        }

    } while (opc != '5');

    return 0;
}

