#pragma once

namespace SGELProdAutomModel {
    using namespace System;

    /// <summary>
    /// Clase que representa un registro de telemetría de producción
    /// </summary>
    public ref class TelemetriaProduccion {
    private:
        int telemetriaId;
        int robotId;
        String^ codigoLote;
        int cantidadProcesada;
        DateTime fechaRegistro;

    public:
        // Constructores
        TelemetriaProduccion();
        TelemetriaProduccion(int telemetriaId, int robotId, String^ codigoLote,
            int cantidadProcesada, DateTime fechaRegistro);

        // Getters y Setters
        int getTelemetriaId();
        void setTelemetriaId(int value);

        int getRobotId();
        void setRobotId(int value);

        String^ getCodigoLote();
        void setCodigoLote(String^ value);

        int getCantidadProcesada();
        void setCantidadProcesada(int value);

        DateTime getFechaRegistro();
        void setFechaRegistro(DateTime value);

        // Métodos
        virtual String^ ToString() override;
        String^ ObtenerFechaFormateada();
    };
}