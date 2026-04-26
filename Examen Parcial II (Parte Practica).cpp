#include <iostream>
#include <fstream>
#include <iomanip>
using namespace std;

double calcularPromedio(double sumaTotal, int totalVentas) { //funcion para caltural el promedio de las ventas
    if (totalVentas > 0){
        return sumaTotal / totalVentas;
    }else{
        return 0;
    }
}

double calcularSubtotal(int cantidad, double precio) { //funcion para calcular subtotal
    return cantidad * precio;
}

double calcularDescuento(double subtotal, int tipoPago) { //funcion para definir y calcular descuento
    double descuento = 0;

    if (subtotal >= 500) {
        descuento += subtotal * 0.05;
    }
    if (tipoPago == 1 && subtotal >= 300) {
        descuento += subtotal * 0.02;
    }
    return descuento;
}

double calcularTotal(double subtotal, double descuento) { //Funcion para calcular total de ventas
    return subtotal - descuento;
}

void mostrarTipoPago(int tipoPago) { //funcion para verificar que tipo de pago ingreso el usuario
    switch (tipoPago) {
        case 1: cout << "Efectivo"; break;
        case 2: cout << "Tarjeta"; break;
        case 3: cout << "Transferencia"; break;
        default: cout << "Desconocido"; break;
    }
}

void registrarVenta() { //funcion para regristrar ventas
    string cliente, producto;
    int cantidad, tipoPago;
    double precio, subtotal, descuento, total;

    cin.ignore(); //limpia un caracter pendiente en el buffer, para al mesclar >> y getline no se corrompa el programa
    cout << "\n--- Registro de Venta ---\n";
    cout << "Nombre del cliente: ";
    getline(cin, cliente);

    cout << "Nombre del producto: ";
    getline(cin, producto);

    // Validar cantidad
    do {
        cout << "Cantidad: ";
        cin >> cantidad;
        if (cantidad <= 0) {
            cout << "Error: la cantidad debe ser mayor a 0\n";
            continue;
        }
        break;
    } while (true);

    // Validar precio
    do {
        cout << "Precio unitario: ";
        cin >> precio;
        if (precio <= 0) {
            cout << "Error: el precio debe ser mayor a 0\n";
            continue;
        }
        break;
    } while (true);

    // Validar tipo de pago
    do {
        cout << "Tipo de pago (1=Efectivo, 2=Tarjeta, 3=Transferencia): ";
        cin >> tipoPago;
        if (tipoPago < 1 || tipoPago > 3) {
            cout << "Error: tipo de pago inválido.\n";
            continue;
        }
        break;
    } while (true);

    subtotal = calcularSubtotal(cantidad, precio);
    descuento = calcularDescuento(subtotal, tipoPago);
    total = calcularTotal(subtotal, descuento);

    ofstream archivo("ventas.txt", ios::app); //Guardado de datos en archivo ventas.txt
    archivo << cliente << "," << producto << "," << cantidad << "," << precio
            << "," << subtotal << "," << descuento << "," << total << "," << tipoPago << endl;
    archivo.close();

    cout << "Venta registrada correctamente.\n";
}

void mostrarVentas() { //funcion para mostrar datos en pantalla
    ifstream archivo("ventas.txt");

    if (!archivo) { //condicion para ver si existe el archivo
        cout << "No se puede abrir el archivo.\n";
        return;
    }

    string cliente, producto;
    int cantidad, tipoPago;
    double precio, subtotal, descuento, total;

    cout << "\n--- Todas las Ventas ---\n";
    while (getline(archivo, cliente, ',')) {
        getline(archivo,producto, ',');
        archivo >> cantidad;
        archivo.ignore();
        archivo >> precio;
        archivo.ignore();
        archivo >> subtotal;
        archivo.ignore();
        archivo >> descuento;
        archivo.ignore();
        archivo >> total;
        archivo.ignore();
        archivo >> tipoPago;
        archivo.ignore();

        //datos que se mostraran en pantalla
        cout << fixed << setprecision(2);
        cout << "Cliente: " << cliente << "\nProducto: " << producto
             << "\nCantidad: " << cantidad << "\nPrecio: Q." << precio
             << "\nSubtotal: Q." << subtotal << "\nDescuento: Q." << descuento
             << "\nTotal: Q." << total << "\nPago: ";
             mostrarTipoPago(tipoPago);
        cout << "\n-----------------------------\n";
    }
    archivo.close();
}

void generarReporte() { //funcion para generar el reporte general
    ifstream archivo("ventas.txt");

    if (!archivo) { //condicion para ver si existe el archivo
        cout << "No se puede abrir el archivo.\n";
        return;
    }

    int totalVentas = 0, efectivo = 0, tarjeta = 0, transferencia = 0, conDescuento = 0;
    double sumaTotal = 0;

    string cliente, producto;
    int cantidad, tipoPago;
    double precio, subtotal, descuento, total;

    //descarta un carácter pendiente en el flujo del archivo, para cuando se mescla >> con getline() no se salte la lectura de cadenas
    while (getline(archivo, cliente, ',')) {
        getline(archivo, producto, ',');
        archivo >> cantidad;
        archivo.ignore();
        archivo >> precio;
        archivo.ignore();
        archivo >> subtotal;
        archivo.ignore();
        archivo >> descuento;
        archivo.ignore();
        archivo >> total;
        archivo.ignore();
        archivo >> tipoPago;
        archivo.ignore();

        totalVentas++;
        sumaTotal += total;

        //condicion para saber que contador de tipo de pago va a aumentar
        if (tipoPago == 1) {
            efectivo++;
        }else if (tipoPago == 2){
            tarjeta++;
        }else { 
            transferencia++;
        }

        if (descuento > 0) {
            conDescuento++;}
    }

    archivo.close();

    cout << fixed << setprecision(2);
    cout << "\n--- Reporte General ---\n";
    cout << "Total de ventas registradas: " << totalVentas << endl;
    cout << "Suma total vendida: Q." << sumaTotal << endl;
    cout << "Promedio de venta: Q." << calcularPromedio(sumaTotal, totalVentas)<< endl;
    cout << "Ventas en efectivo: " << efectivo << endl;
    cout << "Ventas en tarjeta: " << tarjeta << endl;
    cout << "Ventas en transferencia: " << transferencia << endl;
    cout << "Ventas con descuento: " << conDescuento << endl;
}

void buscarVentasPorMonto() { //funcion para buscar ventas por un monto especifico
    double minimo;
    cout << "Ingrese el monto minimo: Q.";
    cin >> minimo;

    ifstream archivo("ventas.txt");

    if (!archivo) {
        cout << "No se puede abrir el archivo\n";
        return;
    }

    string cliente, producto;
    int cantidad, tipoPago;
    double precio, subtotal, descuento, total;

    cout << "\n--- Ventas mayores o iguales a Q." << minimo << " ---\n";
    while (getline(archivo, cliente, ',')) {
        getline(archivo, producto, ',');
        archivo >> cantidad;
        archivo.ignore();
        archivo >> precio;
        archivo.ignore();
        archivo >> subtotal;
        archivo.ignore();
        archivo >> descuento;
        archivo.ignore();
        archivo >> total;
        archivo.ignore();
        archivo >> tipoPago;
        archivo.ignore();

        if (total >= minimo) {
            cout << fixed << setprecision(2);
            cout << "Cliente: " << cliente << "\nProducto: " << producto
                 << "\nCantidad: " << cantidad << "\nPrecio: Q." << precio
                 << "\nSubtotal: Q." << subtotal << "\nDescuento: Q." << descuento
                 << "\nTotal: Q." << total << "\nPago: ";
                mostrarTipoPago(tipoPago);
        cout << "\n-----------------------------\n";
        }
    }
    archivo.close();
}

void menu() { //funcion para mostrar un menu interactivo en la pantalla
    int opcion;
    do {
        cout << "\n===== Sistema de Control de Ventas =====\n";
        cout << "1. Registrar venta" << endl;
        cout << "2. Mostrar todas las ventas" << endl;
        cout << "3. Generar reporte general" << endl;
        cout << "4. Buscar ventas por monto" << endl;
        cout << "5. Salir" << endl;
        cout << "Seleccione una opcion: ";
        cin >> opcion;

        switch (opcion) {
            case 1: 
            registrarVenta(); 
            break;

            case 2: 
            mostrarVentas(); 
            break;

            case 3: 
            generarReporte(); 
            break;

            case 4: 
            buscarVentasPorMonto(); 
            break;

            case 5: 
            cout << "Saliendo del sistema..." << endl; 
            break;

            default: 
            cout << "Opción inválida" << endl; 
            continue;
        }
    } while (opcion != 5);
}

void intentos(){ //funcion para mostrar menu de ingreso de usuario y contraseña para ingresar al sistema de ventas
    //El usuario es David Alvarez la contraseña 123
    string usuario;
    string usuarioreal = "David Alvarez";
    int contrasena;
    int intentos = 3;
    
    while (intentos > 0){
        cout << "Ingrese su usuario: " ;
        getline(cin,usuario);
        cout << "Ingrese su contrase" << char(164) << "a: "; //char(164) sirve para mostrar la ñ en pantalla 
        cin >> contrasena;
        cin.ignore();

        //condicion para verificar que se ingreso bien la contraseña y usuario
        if (usuario == usuarioreal && contrasena == 123){
            cout << "Bienvenido" << endl;
            menu();
            break;
            
        } else {
            cout << "Acceso denegado" << endl;
            intentos --;
        }

        //condicion para calcular si aun hay intentos 
        if (intentos == 0){
            cout << "\nse acabaron los intentos" << endl;
            cout << "No se puede acceder al sistema de Ventas" << endl;
        }
    }
}

int main() {
    //El usuario es David Alvarez y la contraseña 123

    intentos();
    return 0;
}