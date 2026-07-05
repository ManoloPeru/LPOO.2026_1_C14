#include "TelemetriaProduccion.h"

namespace SGELProdAutomModel {
    TelemetriaProduccion::TelemetriaProduccion() {
        this->telemetriaId = 0;
        this->robotId = 0;
        this->codigoLote = "SIN_LOTE";
        this->cantidadProcesada = 0;
        this->fechaRegistro = DateTime::Now;
    }

    TelemetriaProduccion::TelemetriaProduccion(int telemetriaId, int robotId, String^ codigoLote,
        int cantidadProcesada, DateTime fechaRegistro) {
        this->telemetriaId = telemetriaId;
        this->robotId = robotId;
        this->codigoLote = codigoLote;
        this->cantidadProcesada = cantidadProcesada;
        this->fechaRegistro = fechaRegistro;
    }

    int TelemetriaProduccion::getTelemetriaId() { return telemetriaId; }
    void TelemetriaProduccion::setTelemetriaId(int value) { telemetriaId = value; }
    int TelemetriaProduccion::getRobotId() { return robotId; }
    void TelemetriaProduccion::setRobotId(int value) { robotId = value; }
    String^ TelemetriaProduccion::getCodigoLote() { return codigoLote; }
    void TelemetriaProduccion::setCodigoLote(String^ value) { codigoLote = value; }
    int TelemetriaProduccion::getCantidadProcesada() { return cantidadProcesada; }
    void TelemetriaProduccion::setCantidadProcesada(int value) { cantidadProcesada = value; }
    DateTime TelemetriaProduccion::getFechaRegistro() { return fechaRegistro; }
    void TelemetriaProduccion::setFechaRegistro(DateTime value) { fechaRegistro = value; }

    String^ TelemetriaProduccion::ObtenerFechaFormateada() {
        return fechaRegistro.ToString("dd/MM/yyyy HH:mm:ss");
    }

    String^ TelemetriaProduccion::ToString() {
        return String::Format(
            "TelemetriaId: {0}\n  RobotId: {1}\n  Lote: {2}\n  Cantidad: {3}\n  Fecha: {4}",
            telemetriaId, robotId, codigoLote, cantidadProcesada, ObtenerFechaFormateada());
    }
}