-- Verificar y eliminar tablas existentes respetando el orden de dependencia (primero el detalle)
IF OBJECT_ID('dbo.MantenimientoDetalle', 'U') IS NOT NULL
    DROP TABLE MantenimientoDetalle;
GO

IF OBJECT_ID('dbo.Mantenimiento', 'U') IS NOT NULL
    DROP TABLE Mantenimiento;
GO

IF OBJECT_ID('dbo.InspeccionDetalle', 'U') IS NOT NULL 
    DROP TABLE InspeccionDetalle; 
GO 

IF OBJECT_ID('dbo.Inspeccion', 'U') IS NOT NULL 
    DROP TABLE Inspeccion; 
GO 

IF OBJECT_ID('dbo.TelemetriaProduccion', 'U') IS NOT NULL 
    DROP TABLE TelemetriaProduccion; 
GO

IF OBJECT_ID('dbo.UnidadRobotica', 'U') IS NOT NULL
    DROP TABLE UnidadRobotica;
GO


-- Creación de la tabla estructurada para las unidades robóticas
CREATE TABLE UnidadRobotica (
    RobotId         INT PRIMARY KEY,
    Alias           NVARCHAR(100),
    Ubicacion       NVARCHAR(100),
    Estado          NVARCHAR(50),
    GradosLibertad  INT,
    HorasTrabajo    FLOAT
);
GO

-- =============================================================
-- 1. PROCEDIMIENTO PARA RESTRICCIÓN E INSERCIÓN DE UN ROBOT
-- =============================================================
IF OBJECT_ID('dbo.usp_AddRobot', 'P') IS NOT NULL
    DROP PROCEDURE usp_AddRobot;
GO

CREATE PROCEDURE usp_AddRobot
    @RobotId        INT,
    @Alias          NVARCHAR(100),
    @Ubicacion      NVARCHAR(100),
    @Estado         NVARCHAR(50),
    @GradosLibertad INT,
    @HorasTrabajo   FLOAT
AS
BEGIN
    SET NOCOUNT ON;

    INSERT INTO UnidadRobotica (
        RobotId,
        Alias,
        Ubicacion,
        Estado,
        GradosLibertad,
        HorasTrabajo
    )
    VALUES (
        @RobotId,
        @Alias,
        @Ubicacion,
        @Estado,
        @GradosLibertad,
        @HorasTrabajo
    );
END;
GO

-- =============================================================
-- 2. PROCEDIMIENTO PARA CONSULTAR LA FLOTA COMPLETA
-- =============================================================
IF OBJECT_ID('dbo.usp_QueryAllRobots', 'P') IS NOT NULL
    DROP PROCEDURE usp_QueryAllRobots;
GO

CREATE PROCEDURE usp_QueryAllRobots
AS
BEGIN
    SET NOCOUNT ON;

    SELECT
        RobotId,
        Alias,
        Ubicacion,
        Estado,
        GradosLibertad,
        HorasTrabajo
    FROM UnidadRobotica;
END;
GO

-- =============================================================
-- 3. PROCEDIMIENTO PARA ACTUALIZAR PARÁMETROS OPERATIVOS
-- =============================================================
IF OBJECT_ID('dbo.usp_UpdateRobot', 'P') IS NOT NULL
    DROP PROCEDURE usp_UpdateRobot;
GO

CREATE PROCEDURE usp_UpdateRobot
    @RobotId        INT,
    @Alias          NVARCHAR(100),
    @Ubicacion      NVARCHAR(100),
    @Estado         NVARCHAR(50),
    @GradosLibertad INT,
    @HorasTrabajo   FLOAT
AS
BEGIN
    SET NOCOUNT ON;

    UPDATE UnidadRobotica
    SET
        Alias           = @Alias,
        Ubicacion       = @Ubicacion,
        Estado          = @Estado,
        GradosLibertad  = @GradosLibertad,
        HorasTrabajo    = @HorasTrabajo
    WHERE RobotId = @RobotId;
END;
GO

-- =============================================================
-- 4. PROCEDIMIENTO PARA ELIMINAR O DAR DE BAJA UN ROBOT
-- =============================================================
IF OBJECT_ID('dbo.usp_DeleteRobot', 'P') IS NOT NULL
    DROP PROCEDURE usp_DeleteRobot;
GO

CREATE PROCEDURE usp_DeleteRobot
    @RobotId INT
AS
BEGIN
    SET NOCOUNT ON;

    DELETE FROM UnidadRobotica
    WHERE RobotId = @RobotId;
END;
GO

-- =============================================================
-- CARGA DE DATOS DE PRUEBA E INICIALIZACIÓN
-- =============================================================
EXEC usp_AddRobot 1, 'Brazo Antropomórfico A', 'Zona de Pintura', 'Operativo', 6, 1250.5;
EXEC usp_AddRobot 2, 'Manipulador SCARA B', 'Línea de Ensamble 2', 'Mantenimiento', 4, 850.0;
EXEC usp_AddRobot 3, 'Robot Cartesiano C', 'Estación de Empaque', 'Operativo', 3, 3100.2;
GO

-- =============================================================
-- 1. CREACIÓN DE TABLAS (MAESTRO - DETALLE)
-- =============================================================

-- Tabla Maestro: Cabecera del Mantenimiento
CREATE TABLE Mantenimiento (
    MantenimientoId INT PRIMARY KEY IDENTITY(1,1),
    RobotId INT,
    FechaMantenimiento DATETIME DEFAULT GETDATE(),
    Tecnico NVARCHAR(100),
    TipoMantenimiento NVARCHAR(50), -- e.g., 'Preventivo', 'Correctivo', 'Calibración'
    FOREIGN KEY (RobotId) REFERENCES UnidadRobotica(RobotId)
);
GO

-- Tabla Detalle: Actividades específicas ejecutadas
CREATE TABLE MantenimientoDetalle (
    MantenimientoDetailId INT PRIMARY KEY IDENTITY(1,1),
    MantenimientoId INT,
    Actividad NVARCHAR(200), -- e.g., 'Lubricación de ejes', 'Calibración de home'
    DuracionMinutos INT,
    FOREIGN KEY (MantenimientoId) REFERENCES Mantenimiento(MantenimientoId)
);
GO

-- =============================================================
-- 2. PROCEDIMIENTOS ALMACENADOS (STORED PROCEDURES)
-- =============================================================

-- Procedimiento para registrar la Cabecera (Retorna el ID generado)
IF OBJECT_ID('dbo.usp_CreateMantenimiento', 'P') IS NOT NULL
    DROP PROCEDURE usp_CreateMantenimiento;
GO

CREATE PROCEDURE usp_CreateMantenimiento
    @RobotId INT,
    @Tecnico NVARCHAR(100),
    @TipoMantenimiento NVARCHAR(50),
    @MantenimientoId INT OUTPUT
AS
BEGIN
    SET NOCOUNT ON; --No se envía el conteo de filas afectadas al cliente

    INSERT INTO Mantenimiento (RobotId, Tecnico, TipoMantenimiento)
    VALUES (@RobotId, @Tecnico, @TipoMantenimiento);

    -- Captura el último ID autogenerado por la identidad en esta sesión
    SET @MantenimientoId = SCOPE_IDENTITY();
END;
GO

-- Procedimiento para insertar cada Actividad en el Detalle
IF OBJECT_ID('dbo.usp_AddMantenimientoDetail', 'P') IS NOT NULL
    DROP PROCEDURE usp_AddMantenimientoDetail;
GO

CREATE PROCEDURE usp_AddMantenimientoDetail
    @MantenimientoId INT,
    @Actividad NVARCHAR(200),
    @DuracionMinutos INT
AS
BEGIN
    SET NOCOUNT OFF; --Se envía el conteo de filas afectadas (ej: 1, 2, 3...)

    INSERT INTO MantenimientoDetalle (MantenimientoId, Actividad, DuracionMinutos)
    VALUES (@MantenimientoId, @Actividad, @DuracionMinutos);
END;
GO

-- ============================================================
-- 1. TABLAS DE INSPECCIÓN
-- ============================================================

-- Tabla Maestro: Cabecera de Inspección de Calidad del Lote
CREATE TABLE Inspeccion (
    InspeccionId INT PRIMARY KEY IDENTITY(1,1),
    CodigoLote NVARCHAR(50),
    RobotId INT,                                      -- Enlace al brazo robótico responsable de la manufactura
    Inspector NVARCHAR(100),
    FechaInspeccion DATETIME DEFAULT GETDATE(),
    ResultadoGeneral NVARCHAR(20),                    -- 'Aprobado' o 'Observado'
    FOREIGN KEY (RobotId) REFERENCES UnidadRobotica(RobotId)
);
GO

-- Tabla Detalle: Parámetros específicos de tolerancia evaluados
CREATE TABLE InspeccionDetalle (
    InspeccionDetalleId INT PRIMARY KEY IDENTITY(1,1),
    InspeccionId INT,
    Parametro NVARCHAR(100),                          -- e.g., 'Tolerancia Dimensional', 'Acabado Superficial'
    ResultadoParametro NVARCHAR(10),                  -- 'OK' o 'NO OK'
    Notas NVARCHAR(200),                              -- Observaciones técnicas opcionales
    FOREIGN KEY (InspeccionId) REFERENCES Inspeccion(InspeccionId)
);
GO

-- ============================================================
-- 2. PROCEDIMIENTOS ALMACENADOS (STORED PROCEDURES)
-- ============================================================

-- Procedimiento para registrar la Cabecera (Retorna el ID autogenerado)
IF OBJECT_ID('dbo.usp_CreateInspeccion', 'P') IS NOT NULL
    DROP PROCEDURE usp_CreateInspeccion;
GO

CREATE PROCEDURE usp_CreateInspeccion
    @CodigoLote NVARCHAR(50),
    @RobotId INT,
    @Inspector NVARCHAR(100),
    @FechaInspeccion DATETIME = NULL,                -- Parámetro opcional (si es NULL, usa GETDATE())
    @ResultadoGeneral NVARCHAR(20),
    @InspeccionId INT OUTPUT
AS
BEGIN
    SET NOCOUNT ON;

    -- Si no se proporciona fecha, usar la fecha actual
    IF @FechaInspeccion IS NULL
        SET @FechaInspeccion = GETDATE();

    INSERT INTO Inspeccion (
        CodigoLote,
        RobotId,
        Inspector,
        FechaInspeccion,
        ResultadoGeneral
    )
    VALUES (
        @CodigoLote,
        @RobotId,
        @Inspector,
        @FechaInspeccion,
        @ResultadoGeneral
    );

    -- Captura el ID incremental generado en esta transacción
    SET @InspeccionId = SCOPE_IDENTITY();
END;
GO

-- Procedimiento para insertar cada Parámetro de Control en el Detalle
IF OBJECT_ID('dbo.usp_AddInspeccionDetail', 'P') IS NOT NULL
    DROP PROCEDURE usp_AddInspeccionDetail;
GO

CREATE PROCEDURE usp_AddInspeccionDetail
    @InspeccionId INT,
    @Parametro NVARCHAR(100),
    @ResultadoParametro NVARCHAR(50),
    @Notas NVARCHAR(200)
AS
BEGIN
    SET NOCOUNT OFF; --En OFF para que se envía el conteo de filas afectadas (ej: 1, 2, 3...)

    INSERT INTO InspeccionDetalle (
        InspeccionId,
        Parametro,
        ResultadoParametro,
        Notas
    )
    VALUES (
        @InspeccionId,
        @Parametro,
        @ResultadoParametro,
        @Notas
    );
END;
GO

/* 
============================================================ 
CREACIÓN DE LA TABLA TELEMETRIA_PRODUCCION 
============================================================ 
*/ 
CREATE TABLE TelemetriaProduccion ( 
    TelemetriaId INT IDENTITY(1,1) PRIMARY KEY, -- Identificador único del registro 
    RobotId INT NOT NULL, -- Enlace al brazo robótico que procesó el lote 
    CodigoLote NVARCHAR(50) NOT NULL, -- Código identificador del lote de producción
    CantidadProcesada INT NOT NULL, -- Unidades ensambladas con éxito 
    FechaRegistro DATETIME NOT NULL DEFAULT GETDATE(),-- Estampa de tiempo de la telemetría 
    FOREIGN KEY (RobotId) REFERENCES UnidadRobotica(RobotId) 
); 
GO 

/* 
============================================================ 
INSERCIÓN DE DATOS DE EJEMPLO (TELEMETRÍA HISTÓRICA) 
============================================================ 
*/
-- Inserción de lotes simulando desfases de tiempo (minutos y horas) para las unidades robóticas 1, 2 y 3 
INSERT INTO TelemetriaProduccion (RobotId, CodigoLote, CantidadProcesada, FechaRegistro) VALUES 
(1, 'Lote-R1A', 120, DATEADD(MINUTE, -45, GETDATE())), (1, 'Lote-R1B', 150, DATEADD(MINUTE, -15, GETDATE())), 
(2, 'Lote-R2A', 85, DATEADD(HOUR, -2, GETDATE())), (2, 'Lote-R2B', 98, DATEADD(MINUTE, -30, GETDATE())), 
(3, 'Lote-R3A', 210, DATEADD(HOUR, -1, GETDATE())); 
GO 

/* ============================================================ 
PROCEDIMIENTO ALMACENADO PARA EL MONITOREO DEL HILO 
============================================================ 
*/
CREATE PROCEDURE usp_QueryProductionByRobot 
    @RobotId INT 
AS 
BEGIN 
    SET NOCOUNT ON; 
    -- Selecciona el historial de producción ordenando por la estampa de tiempo más reciente 
    SELECT TelemetriaId, RobotId, CodigoLote, CantidadProcesada, FechaRegistro 
    FROM TelemetriaProduccion WHERE RobotId = @RobotId 
    ORDER BY FechaRegistro DESC; 
END; 
GO 

/* ============================================================ 
CONSULTA DE VERIFICACIÓN INICIAL 
============================================================ 
*/ 
EXEC usp_QueryProductionByRobot @RobotId = 1; 
GO
