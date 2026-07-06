#pragma once

namespace SGELProdAutomView {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Collections::Generic;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;
	using namespace System::Threading; // Para manejo de hilos (Thread)
	using namespace SGELProdAutomModel;
	using namespace SGELProdAutomController;

	/// <summary>
	/// Resumen de frmMonitoreoTelemetria
	/// </summary>
	public ref class frmMonitoreoTelemetria : public System::Windows::Forms::Form
	{
	public:
		frmMonitoreoTelemetria(void)
		{
			InitializeComponent();			
		}

	protected:
		/// <summary>
		/// Limpiar los recursos que se estén usando.
		/// </summary>
		~frmMonitoreoTelemetria()
		{
			// Detener el hilo al cerrar el formulario
			DetenerMonitoreo();

			if (components)
			{
				delete components;
			}
		}

	private:
		/// <summary>
		/// Variable del diseñador necesaria.
		/// </summary>
		System::ComponentModel::Container ^components;

		// =====================================================================
		// VARIABLES DE TRABAJO
		// =====================================================================
		/// <summary>
		/// Controlador para acceder a la lógica de negocio y base de datos
		/// </summary>
		RobotController^ robotController;
		
		/// <summary>
		/// Hilo secundario que ejecuta el monitoreo en background
		/// </summary>
		Thread^ hiloMonitoreo;
		
		/// <summary>
		/// Bandera que indica si el monitoreo está activo
		/// Se usa para controlar el ciclo de vida del hilo
		/// </summary>
		bool monitoreoActivo;
		
		/// <summary>
		/// ID del robot que está siendo monitoreado actualmente
		/// </summary>
		int robotIdSeleccionado;
		
		/// <summary>
		/// Segundos restantes para la próxima actualización automática
		/// Se actualiza en cada ciclo del hilo
		/// </summary>
		int segundosProximoRefresh;
		
		/// <summary>
		/// Fecha y hora de la última actualización exitosa
		/// </summary>
		DateTime ultimaActualizacion;

		/// <summary>
		/// Generador de números aleatorios para intervalos entre 3 y 10 segundos
		/// Static para compartir entre todas las instancias
		/// </summary>
		static Random^ random = gcnew Random();


	private: System::Windows::Forms::GroupBox^ grpSeleccion;
	private: System::Windows::Forms::ComboBox^ cmbUnidadRobotica;
	private: System::Windows::Forms::Label^ lblRobot;
	private: System::Windows::Forms::Button^ btnDetenerMonitoreo;
	private: System::Windows::Forms::Button^ btnIniciarMonitoreo;
	private: System::Windows::Forms::Button^ btnConsultaManual;
	private: System::Windows::Forms::GroupBox^ grpTelemetria;
	private: System::Windows::Forms::DataGridView^ dgvTelemetria;
	private: System::Windows::Forms::DataGridViewTextBoxColumn^ colTelemetriaId;
	private: System::Windows::Forms::DataGridViewTextBoxColumn^ colCodigoLote;
	private: System::Windows::Forms::DataGridViewTextBoxColumn^ colCantidad;
	private: System::Windows::Forms::DataGridViewTextBoxColumn^ colFecha;
	private: System::Windows::Forms::Label^ lblUltimaActualizacion;
	private: System::Windows::Forms::Label^ lblTotalRegistros;
	private: System::Windows::Forms::Label^ lblEstadoHilo;
	private: System::Windows::Forms::Label^ lblProximoRefresh;

		

		#pragma region Windows Form Designer generated code
		/// <summary>
		/// Método necesario para admitir el Diseñador. No se puede modificar
		/// el contenido de este método con el editor de código.
		/// </summary>
		void InitializeComponent(void)
		{
			System::Windows::Forms::DataGridViewCellStyle^ dataGridViewCellStyle1 = (gcnew System::Windows::Forms::DataGridViewCellStyle());
			this->grpSeleccion = (gcnew System::Windows::Forms::GroupBox());
			this->btnDetenerMonitoreo = (gcnew System::Windows::Forms::Button());
			this->btnIniciarMonitoreo = (gcnew System::Windows::Forms::Button());
			this->btnConsultaManual = (gcnew System::Windows::Forms::Button());
			this->cmbUnidadRobotica = (gcnew System::Windows::Forms::ComboBox());
			this->lblRobot = (gcnew System::Windows::Forms::Label());
			this->grpTelemetria = (gcnew System::Windows::Forms::GroupBox());
			this->dgvTelemetria = (gcnew System::Windows::Forms::DataGridView());
			this->colTelemetriaId = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
			this->colCodigoLote = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
			this->colCantidad = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
			this->colFecha = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
			this->lblUltimaActualizacion = (gcnew System::Windows::Forms::Label());
			this->lblTotalRegistros = (gcnew System::Windows::Forms::Label());
			this->lblEstadoHilo = (gcnew System::Windows::Forms::Label());
			this->lblProximoRefresh = (gcnew System::Windows::Forms::Label());
			this->grpSeleccion->SuspendLayout();
			this->grpTelemetria->SuspendLayout();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvTelemetria))->BeginInit();
			this->SuspendLayout();
			// 
			// grpSeleccion
			// 
			this->grpSeleccion->Controls->Add(this->btnDetenerMonitoreo);
			this->grpSeleccion->Controls->Add(this->btnIniciarMonitoreo);
			this->grpSeleccion->Controls->Add(this->btnConsultaManual);
			this->grpSeleccion->Controls->Add(this->cmbUnidadRobotica);
			this->grpSeleccion->Controls->Add(this->lblRobot);
			this->grpSeleccion->Location = System::Drawing::Point(12, 12);
			this->grpSeleccion->Name = L"grpSeleccion";
			this->grpSeleccion->Size = System::Drawing::Size(747, 196);
			this->grpSeleccion->TabIndex = 26;
			this->grpSeleccion->TabStop = false;
			this->grpSeleccion->Text = L"Selección de Robot";
			// 
			// btnDetenerMonitoreo
			// 
			this->btnDetenerMonitoreo->BackColor = System::Drawing::SystemColors::ControlDarkDark;
			this->btnDetenerMonitoreo->ForeColor = System::Drawing::Color::White;
			this->btnDetenerMonitoreo->Location = System::Drawing::Point(510, 111);
			this->btnDetenerMonitoreo->Margin = System::Windows::Forms::Padding(7);
			this->btnDetenerMonitoreo->Name = L"btnDetenerMonitoreo";
			this->btnDetenerMonitoreo->Size = System::Drawing::Size(192, 61);
			this->btnDetenerMonitoreo->TabIndex = 26;
			this->btnDetenerMonitoreo->Text = L"Detener monitoreo";
			this->btnDetenerMonitoreo->UseVisualStyleBackColor = false;
			this->btnDetenerMonitoreo->Click += gcnew System::EventHandler(this, &frmMonitoreoTelemetria::btnDetenerMonitoreo_Click);
			// 
			// btnIniciarMonitoreo
			// 
			this->btnIniciarMonitoreo->BackColor = System::Drawing::SystemColors::ControlDarkDark;
			this->btnIniciarMonitoreo->ForeColor = System::Drawing::Color::White;
			this->btnIniciarMonitoreo->Location = System::Drawing::Point(282, 111);
			this->btnIniciarMonitoreo->Margin = System::Windows::Forms::Padding(7);
			this->btnIniciarMonitoreo->Name = L"btnIniciarMonitoreo";
			this->btnIniciarMonitoreo->Size = System::Drawing::Size(192, 61);
			this->btnIniciarMonitoreo->TabIndex = 25;
			this->btnIniciarMonitoreo->Text = L"Iniciar monitoreo";
			this->btnIniciarMonitoreo->UseVisualStyleBackColor = false;
			this->btnIniciarMonitoreo->Click += gcnew System::EventHandler(this, &frmMonitoreoTelemetria::btnIniciarMonitoreo_Click);
			// 
			// btnConsultaManual
			// 
			this->btnConsultaManual->BackColor = System::Drawing::SystemColors::ControlDarkDark;
			this->btnConsultaManual->ForeColor = System::Drawing::Color::White;
			this->btnConsultaManual->Location = System::Drawing::Point(50, 111);
			this->btnConsultaManual->Margin = System::Windows::Forms::Padding(7);
			this->btnConsultaManual->Name = L"btnConsultaManual";
			this->btnConsultaManual->Size = System::Drawing::Size(192, 61);
			this->btnConsultaManual->TabIndex = 24;
			this->btnConsultaManual->Text = L"Consulta manual";
			this->btnConsultaManual->UseVisualStyleBackColor = false;
			this->btnConsultaManual->Click += gcnew System::EventHandler(this, &frmMonitoreoTelemetria::btnConsultaManual_Click);
			// 
			// cmbUnidadRobotica
			// 
			this->cmbUnidadRobotica->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(255)),
				static_cast<System::Int32>(static_cast<System::Byte>(255)), static_cast<System::Int32>(static_cast<System::Byte>(192)));
			this->cmbUnidadRobotica->FormattingEnabled = true;
			this->cmbUnidadRobotica->Location = System::Drawing::Point(210, 42);
			this->cmbUnidadRobotica->Margin = System::Windows::Forms::Padding(11);
			this->cmbUnidadRobotica->Name = L"cmbUnidadRobotica";
			this->cmbUnidadRobotica->Size = System::Drawing::Size(509, 32);
			this->cmbUnidadRobotica->TabIndex = 13;
			// 
			// lblRobot
			// 
			this->lblRobot->AutoSize = true;
			this->lblRobot->Location = System::Drawing::Point(21, 45);
			this->lblRobot->Name = L"lblRobot";
			this->lblRobot->Size = System::Drawing::Size(175, 24);
			this->lblRobot->TabIndex = 0;
			this->lblRobot->Text = L"Robot a monitorear:";
			// 
			// grpTelemetria
			// 
			this->grpTelemetria->Controls->Add(this->dgvTelemetria);
			this->grpTelemetria->Location = System::Drawing::Point(12, 214);
			this->grpTelemetria->Name = L"grpTelemetria";
			this->grpTelemetria->Size = System::Drawing::Size(747, 394);
			this->grpTelemetria->TabIndex = 27;
			this->grpTelemetria->TabStop = false;
			this->grpTelemetria->Text = L"Registros de Telemetría";
			// 
			// dgvTelemetria
			// 
			this->dgvTelemetria->BackgroundColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(255)),
				static_cast<System::Int32>(static_cast<System::Byte>(255)), static_cast<System::Int32>(static_cast<System::Byte>(192)));
			dataGridViewCellStyle1->Alignment = System::Windows::Forms::DataGridViewContentAlignment::MiddleLeft;
			dataGridViewCellStyle1->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(255)),
				static_cast<System::Int32>(static_cast<System::Byte>(255)), static_cast<System::Int32>(static_cast<System::Byte>(192)));
			dataGridViewCellStyle1->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 14.25F, System::Drawing::FontStyle::Regular,
				System::Drawing::GraphicsUnit::Point, static_cast<System::Byte>(0)));
			dataGridViewCellStyle1->ForeColor = System::Drawing::SystemColors::WindowText;
			dataGridViewCellStyle1->SelectionBackColor = System::Drawing::SystemColors::Highlight;
			dataGridViewCellStyle1->SelectionForeColor = System::Drawing::SystemColors::HighlightText;
			dataGridViewCellStyle1->WrapMode = System::Windows::Forms::DataGridViewTriState::True;
			this->dgvTelemetria->ColumnHeadersDefaultCellStyle = dataGridViewCellStyle1;
			this->dgvTelemetria->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::AutoSize;
			this->dgvTelemetria->Columns->AddRange(gcnew cli::array< System::Windows::Forms::DataGridViewColumn^  >(4) {
				this->colTelemetriaId,
					this->colCodigoLote, this->colCantidad, this->colFecha
			});
			this->dgvTelemetria->Location = System::Drawing::Point(7, 29);
			this->dgvTelemetria->Margin = System::Windows::Forms::Padding(4);
			this->dgvTelemetria->Name = L"dgvTelemetria";
			this->dgvTelemetria->RowHeadersWidth = 51;
			this->dgvTelemetria->RowTemplate->Height = 24;
			this->dgvTelemetria->Size = System::Drawing::Size(720, 349);
			this->dgvTelemetria->TabIndex = 25;
			// 
			// colTelemetriaId
			// 
			this->colTelemetriaId->HeaderText = L"Id";
			this->colTelemetriaId->MinimumWidth = 6;
			this->colTelemetriaId->Name = L"colTelemetriaId";
			this->colTelemetriaId->Width = 70;
			// 
			// colCodigoLote
			// 
			this->colCodigoLote->HeaderText = L"CodigoLote";
			this->colCodigoLote->MinimumWidth = 6;
			this->colCodigoLote->Name = L"colCodigoLote";
			this->colCodigoLote->Width = 150;
			// 
			// colCantidad
			// 
			this->colCantidad->HeaderText = L"Cantidad";
			this->colCantidad->MinimumWidth = 6;
			this->colCantidad->Name = L"colCantidad";
			this->colCantidad->Width = 250;
			// 
			// colFecha
			// 
			this->colFecha->HeaderText = L"Fec.Registro";
			this->colFecha->MinimumWidth = 6;
			this->colFecha->Name = L"colFecha";
			this->colFecha->Width = 160;
			// 
			// lblUltimaActualizacion
			// 
			this->lblUltimaActualizacion->AutoSize = true;
			this->lblUltimaActualizacion->Location = System::Drawing::Point(792, 41);
			this->lblUltimaActualizacion->Name = L"lblUltimaActualizacion";
			this->lblUltimaActualizacion->Size = System::Drawing::Size(190, 24);
			this->lblUltimaActualizacion->TabIndex = 28;
			this->lblUltimaActualizacion->Text = L"Última actualización: -";
			// 
			// lblTotalRegistros
			// 
			this->lblTotalRegistros->AutoSize = true;
			this->lblTotalRegistros->Location = System::Drawing::Point(792, 101);
			this->lblTotalRegistros->Name = L"lblTotalRegistros";
			this->lblTotalRegistros->Size = System::Drawing::Size(147, 24);
			this->lblTotalRegistros->TabIndex = 29;
			this->lblTotalRegistros->Text = L"Total registros: 0";
			// 
			// lblEstadoHilo
			// 
			this->lblEstadoHilo->AutoSize = true;
			this->lblEstadoHilo->Location = System::Drawing::Point(796, 155);
			this->lblEstadoHilo->Name = L"lblEstadoHilo";
			this->lblEstadoHilo->Size = System::Drawing::Size(125, 24);
			this->lblEstadoHilo->TabIndex = 30;
			this->lblEstadoHilo->Text = L"[X] DETENIDO";
			// 
			// lblProximoRefresh
			// 
			this->lblProximoRefresh->AutoSize = true;
			this->lblProximoRefresh->Location = System::Drawing::Point(800, 214);
			this->lblProximoRefresh->Name = L"lblProximoRefresh";
			this->lblProximoRefresh->Size = System::Drawing::Size(208, 24);
			this->lblProximoRefresh->TabIndex = 31;
			this->lblProximoRefresh->Text = L"Próxima actualización: -";
			// 
			// frmMonitoreoTelemetria
			// 
			this->AutoScaleDimensions = System::Drawing::SizeF(11, 24);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->ClientSize = System::Drawing::Size(1210, 734);
			this->Controls->Add(this->lblProximoRefresh);
			this->Controls->Add(this->lblEstadoHilo);
			this->Controls->Add(this->lblTotalRegistros);
			this->Controls->Add(this->lblUltimaActualizacion);
			this->Controls->Add(this->grpTelemetria);
			this->Controls->Add(this->grpSeleccion);
			this->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 14.25F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->Margin = System::Windows::Forms::Padding(6);
			this->Name = L"frmMonitoreoTelemetria";
			this->Text = L"Monitoreo Concurrente de Telemetría - Línea de Producción";
			this->FormClosing += gcnew System::Windows::Forms::FormClosingEventHandler(this, &frmMonitoreoTelemetria::frmMonitoreoTelemetria_FormClosing);
			this->Load += gcnew System::EventHandler(this, &frmMonitoreoTelemetria::frmMonitoreoTelemetria_Load);
			this->grpSeleccion->ResumeLayout(false);
			this->grpSeleccion->PerformLayout();
			this->grpTelemetria->ResumeLayout(false);
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvTelemetria))->EndInit();
			this->ResumeLayout(false);
			this->PerformLayout();

		}
#pragma endregion
	private: System::Void frmMonitoreoTelemetria_Load(System::Object^ sender, System::EventArgs^ e) {
		// Inicializar variables de trabajo
		InicializarFormulario();
	}
	
	/// <summary>
	/// Evento Click del botón "Consulta manual"
	/// Realiza una consulta única de telemetría y actualiza la grilla
	/// </summary>
	private: System::Void btnConsultaManual_Click(System::Object^ sender, System::EventArgs^ e) {
		if (cmbUnidadRobotica->SelectedIndex == -1) {
			MessageBox::Show("Seleccione un robot para consultar.", "Aviso",
				MessageBoxButtons::OK, MessageBoxIcon::Information);
			return;
		}
		// Obtener el ID del robot seleccionado
		Object^ item = cmbUnidadRobotica->SelectedItem;
		if (item != nullptr) {
			String^ sRobotId = cmbUnidadRobotica->SelectedValue->ToString();
			int robotId = Int32::Parse(sRobotId);
			// Consultar telemetría
			List<TelemetriaProduccion^>^ datos = ConsultarTelemetria(robotId);
			if (datos != nullptr) {
				ultimaActualizacion = DateTime::Now;
				ActualizarGrillaSeguro(datos);
			}
		}
	}

/// <summary>
/// Evento Click del botón "Iniciar monitoreo"
/// Inicia el hilo secundario para monitoreo automático
/// </summary>
private: System::Void btnIniciarMonitoreo_Click(System::Object^ sender, System::EventArgs^ e) {
	IniciarMonitoreo();
}

/// <summary>
/// Evento Click del botón "Detener monitoreo"
/// Detiene el hilo secundario de monitoreo
/// </summary>
private: System::Void btnDetenerMonitoreo_Click(System::Object^ sender, System::EventArgs^ e) {
	DetenerMonitoreo();
}

/// <summary>
/// Evento FormClosing del formulario
/// Se ejecuta cuando el usuario cierra el formulario
/// Asegura que el hilo se detenga correctamente
/// </summary>
private: System::Void frmMonitoreoTelemetria_FormClosing(System::Object^ sender, System::Windows::Forms::FormClosingEventArgs^ e) {
	DetenerMonitoreo();
}


	// =====================================================================
	// MÉTODOS DE INICIALIZACIÓN
	// =====================================================================

	/// <summary>
	/// Inicializa las variables de trabajo y carga los datos iniciales
	/// Se ejecuta en el constructor del formulario
	/// </summary>
	   void InicializarFormulario() {
		   // 1. Crear el controlador
		   robotController = gcnew RobotController();

		   // 2. Inicializar variables de estado
		   monitoreoActivo = false;           // Monitoreo desactivado al inicio
		   hiloMonitoreo = nullptr;           // Sin hilo creado
		   robotIdSeleccionado = 0;            // Sin robot seleccionado
		   segundosProximoRefresh = 5;         // Valor inicial
		   ultimaActualizacion = DateTime::Now;

		   // 3. Cargar robots en el ComboBox
		   CargarRobots();

		   // 4. Actualizar la interfaz de usuario según el estado
		   ActualizarEstadoUI();
	   }

	/// <summary>
	/// Carga la lista de robots desde la base de datos
	/// y los muestra en el ComboBox
	/// </summary>
	   void CargarRobots() {
		   try {
			   // Paso 1: Obtener todos los robots desde el controlador
			   RobotController^ robotController = gcnew RobotController();
			   List<UnidadRobotica^>^ listaUnidadRobotica = robotController->ObtenerTodosRobots();

			   // Paso 2: Crear una lista de pares (ID, Alias) para el ComboBox
			   List<KeyValuePair<String^, String^>>^ items = gcnew List<KeyValuePair<String^, String^>>();
			   for each(UnidadRobotica ^ obj in listaUnidadRobotica) {
				   int robotId = obj->getRobotId();
				   String^ alias = obj->getAlias();
				   // Agregar a la lista: ID como clave, Alias como valor
				   items->Add(KeyValuePair<String^, String^>(robotId.ToString(), alias));
			   }

			   // Paso 3: Configurar el ComboBox
			   // DisplayMember = "Value" muestra el Alias (nombre descriptivo)
			   // ValueMember = "Key" mantiene el ID como valor interno
			   cmbUnidadRobotica->DataSource = items;
			   cmbUnidadRobotica->DisplayMember = "Value";
			   cmbUnidadRobotica->ValueMember = "Key";
			   cmbUnidadRobotica->SelectedIndex = -1;  // Sin selección inicial

			   // Paso 4: Seleccionar el primer elemento por defecto si hay datos
			   if (cmbUnidadRobotica->Items->Count > 0) {
				   cmbUnidadRobotica->SelectedIndex = 0;
			   }
		   }
		   catch (Exception^ ex) {
			   MessageBox::Show("Error al cargar robots: " + ex->Message, "Error",
				   MessageBoxButtons::OK, MessageBoxIcon::Error);
		   }
	   }

	// =====================================================================
	// MÉTODOS DE ACTUALIZACIÓN DE UI (HILO PRINCIPAL)
	// =====================================================================

	/// <summary>
	/// Actualiza el estado de los controles según si el monitoreo está activo
	/// Habilita/Deshabilita botones según corresponda
	/// </summary>
	   void ActualizarEstadoUI() {
		   // Determinar si hay un robot seleccionado
		   bool hayRobotSeleccionado = (cmbUnidadRobotica->SelectedIndex != -1);

		   // Configurar botones según el estado
		   // Consulta manual: disponible si hay robot y el monitoreo está detenido
		   btnConsultaManual->Enabled = hayRobotSeleccionado && !monitoreoActivo;

		   // Iniciar monitoreo: disponible si hay robot y el monitoreo está detenido
		   btnIniciarMonitoreo->Enabled = hayRobotSeleccionado && !monitoreoActivo;

		   // Detener monitoreo: disponible solo si el monitoreo está activo
		   btnDetenerMonitoreo->Enabled = monitoreoActivo;

		   // ComboBox: habilitado solo cuando el monitoreo está detenido
		   cmbUnidadRobotica->Enabled = !monitoreoActivo;

		   // Actualizar texto y color del estado del hilo
		   lblEstadoHilo->Text = monitoreoActivo ? "[-] ACTIVO" : "[X] DETENIDO";
		   lblEstadoHilo->ForeColor = monitoreoActivo ? Color::Green : Color::Red;
	   }

	/// <summary>
	/// Actualiza la información de estado en la interfaz
	/// Muestra el total de registros, última actualización y próximo refresh
	/// </summary>
	/// <param name="totalRegistros">Número de registros mostrados</param>
	   void ActualizarInformacionUI(int totalRegistros) {
		   lblTotalRegistros->Text = String::Format("Total registros: {0}", totalRegistros);
		   lblUltimaActualizacion->Text = String::Format("Última actualización: {0:HH:mm:ss}", ultimaActualizacion);
		   lblProximoRefresh->Text = String::Format("Próxima actualización: {0}s", segundosProximoRefresh);
	   }

	// =====================================================================
	// MÉTODO SEGURO PARA ACTUALIZAR EL DataGridView (THREAD-SAFE)
	// =====================================================================

	/// <summary>
	/// Actualiza el DataGridView con los datos de telemetría de forma segura
	/// Si se llama desde un hilo secundario, usa Invoke para delegar al hilo principal
	/// </summary>
	/// <param name="listaTelemetria">Lista de registros de telemetría</param>
	   void ActualizarGrillaSeguro(List<TelemetriaProduccion^>^ listaTelemetria) {
		   // PASO 1: Verificar si estamos en el hilo principal
		   if (this->InvokeRequired) {
			   // ❌ Estamos en hilo secundario
			   // ✅ Usar Invoke para delegar al hilo principal
			   Action<List<TelemetriaProduccion^>^>^ actualizar = gcnew Action<List<TelemetriaProduccion^>^>(this, &frmMonitoreoTelemetria::ActualizarGrillaSeguro);
			   this->Invoke(actualizar, listaTelemetria);
			   return; // Salir, la actualización se hará en el hilo principal
		   }

		   // PASO 2: ✅ Estamos en el hilo principal
		   // Es seguro actualizar los controles directamente
		   try {
			   // Limpiar filas existentes
			   dgvTelemetria->Rows->Clear();

			   // Agregar nuevas filas
			   if (listaTelemetria != nullptr && listaTelemetria->Count > 0) {
				   for each(TelemetriaProduccion ^ telemetria in listaTelemetria) {
					   array<String^>^ fila = gcnew array<String^>(4);
					   fila[0] = telemetria->getTelemetriaId().ToString();
					   fila[1] = telemetria->getCodigoLote();
					   fila[2] = telemetria->getCantidadProcesada().ToString();
					   fila[3] = telemetria->ObtenerFechaFormateada();
					   dgvTelemetria->Rows->Add(fila);
				   }
			   }

			   // Actualizar información de estado
			   ActualizarInformacionUI(listaTelemetria != nullptr ? listaTelemetria->Count : 0);
		   }
		   catch (Exception^ ex) {
			   Console::WriteLine("Error al actualizar grilla: " + ex->Message);
		   }
	   }

	// =====================================================================
	// MÉTODO DE CONSULTA DE TELEMETRÍA (Thread-Safe)
	// =====================================================================
	/// <summary>
	/// Consulta la telemetría de un robot específico
	/// Este método es Thread-Safe y puede ser llamado desde cualquier hilo
	/// </summary>
	/// <param name="robotId">ID del robot</param>
	/// <returns>Lista de registros de telemetría</returns>
	   List<TelemetriaProduccion^>^ ConsultarTelemetria(int robotId) {
		   try {
			   // Llamar al controlador para ejecutar el SP
			   return robotController->ConsultarTelemetriaProduccion(robotId);
		   }
		   catch (Exception^ ex) {
			   Console::WriteLine("Error en ConsultarTelemetria: " + ex->Message);
			   // Retornar lista vacía en caso de error
			   return gcnew List<TelemetriaProduccion^>();
		   }
	   }

	// =====================================================================
	// MÉTODO DEL HILO SECUNDARIO (BACKGROUND THREAD)
	// =====================================================================

	/// <summary>
	/// Método que ejecuta el hilo secundario de monitoreo
	/// Ciclo infinito que consulta telemetría en intervalos aleatorios
	/// </summary>
	   void ThreadMonitoreo() {
		   // Capturar el RobotId antes de iniciar el bucle
		   int robotIdLocal = robotIdSeleccionado;

		   // Bucle principal del hilo
		   while (monitoreoActivo) {
			   try {
				   // =============================================================
				   // PASO 1: Generar intervalo aleatorio entre 3 y 10 segundos
				   // =============================================================
				   int intervalo = random->Next(3, 11);
				   segundosProximoRefresh = intervalo;

				   // =============================================================
				   // PASO 2: Actualizar la UI con el próximo intervalo
				   // Usando Invoke para que el hilo principal actualice el label
				   // =============================================================
				   // 🔑 EXPLICACIÓN DE this->Invoke:
				   // - this: el formulario actual
				   // - Invoke: método que ejecuta un delegado en el hilo principal
				   // - gcnew Action: crea un delegado que apunta a ActualizarProximoRefresh
				   // - &: obtiene la dirección del método
				   // 
				   // EFECTO: El hilo principal ejecutará ActualizarProximoRefresh()
				   // y actualizará lblProximoRefresh con el texto "Próxima actualización: Xs"
				   // =============================================================
				   this->Invoke(gcnew Action(this, &frmMonitoreoTelemetria::ActualizarProximoRefresh));

				   // =============================================================
				   // PASO 3: Esperar el intervalo (sin bloquear la UI)
				   // =============================================================
				   // El hilo secundario duerme, la UI sigue respondiendo
				   for (int i = 0; i < intervalo && monitoreoActivo; i++) {
					   Thread::Sleep(1000);  // Dormir 1 segundo
				   }

				   // =============================================================
				   // PASO 4: Verificar si aún debe continuar
				   // =============================================================
				   if (!monitoreoActivo) break;

				   // =============================================================
				   // PASO 5: Consultar la telemetría en la base de datos
				   // =============================================================
				   List<TelemetriaProduccion^>^ datos = ConsultarTelemetria(robotIdLocal);

				   // =============================================================
				   // PASO 6: Actualizar la grilla de forma segura
				   // =============================================================
				   if (datos != nullptr) {
					   ultimaActualizacion = DateTime::Now;
					   ActualizarGrillaSeguro(datos);  // Este método usa Invoke internamente
				   }

				   // =============================================================
				   // PASO 7: Actualizar estado en UI
				   // =============================================================
				   this->Invoke(gcnew Action(this, &frmMonitoreoTelemetria::ActualizarEstadoHilo));
			   }
			   catch (ThreadAbortException^) {
				   // Hilo abortado, salir limpiamente
				   break;
			   }
			   catch (Exception^ ex) {
				   Console::WriteLine("Error en hilo de monitoreo: " + ex->Message);
				   // Esperar antes de reintentar
				   Thread::Sleep(5000);
			   }
		   }

		   // =============================================================
		   // PASO 8: El hilo ha terminado
		   // =============================================================
		   monitoreoActivo = false;
		   this->Invoke(gcnew Action(this, &frmMonitoreoTelemetria::ActualizarEstadoUI));
	   }

	// =====================================================================
	// MÉTODOS AUXILIARES PARA INVOKE
	// =====================================================================
	/// <summary>
	/// Actualiza el label de próxima actualización en la UI
	/// Este método se ejecuta en el hilo principal via Invoke
	/// </summary>
	   void ActualizarProximoRefresh() {
		   lblProximoRefresh->Text = String::Format("Próxima actualización: {0}s", segundosProximoRefresh);
	   }

	/// <summary>
	/// Actualiza el estado del hilo en la UI
	/// Este método se ejecuta en el hilo principal via Invoke
	/// </summary>
	   void ActualizarEstadoHilo() {
		   lblEstadoHilo->Text = "[-] ACTIVO";
		   lblEstadoHilo->ForeColor = Color::Green;
	   }

	// =====================================================================
	// MÉTODOS DE CONTROL DEL MONITOREO
	// =====================================================================
	/// <summary>
	/// Inicia el monitoreo automático
	/// Crea y lanza el hilo secundario
	/// </summary>
	   void IniciarMonitoreo() {
		   // Verificar que el monitoreo no esté ya activo
		   if (monitoreoActivo) return;

		   // Verificar que se haya seleccionado un robot
		   if (cmbUnidadRobotica->SelectedIndex == -1) {
			   MessageBox::Show("Seleccione un robot para monitorear.", "Aviso",
				   MessageBoxButtons::OK, MessageBoxIcon::Information);
			   return;
		   }

		   // Obtener el RobotId del item seleccionado
		   Object^ item = cmbUnidadRobotica->SelectedItem;
		   if (item == nullptr) return;

		   // Extraer el ID del robot
		   String^ sRobotId = cmbUnidadRobotica->SelectedValue->ToString();
		   robotIdSeleccionado = Int32::Parse(sRobotId);

		   // =============================================================
		   // PASO 1: Activar el monitoreo y actualizar la UI
		   // =============================================================
		   monitoreoActivo = true;
		   ActualizarEstadoUI();

		   // =============================================================
		   // PASO 2: Crear y lanzar el hilo secundario
		   // =============================================================
		   // ThreadStart: delegado que apunta al método que ejecutará el hilo
		   // IsBackground = true: el hilo termina cuando la app se cierra
		   // =============================================================
		   hiloMonitoreo = gcnew Thread(gcnew ThreadStart(this, &frmMonitoreoTelemetria::ThreadMonitoreo));
		   hiloMonitoreo->IsBackground = true;
		   hiloMonitoreo->Start();

		   // =============================================================
		   // PASO 3: Consulta inicial inmediata
		   // =============================================================
		   List<TelemetriaProduccion^>^ datosIniciales = ConsultarTelemetria(robotIdSeleccionado);
		   if (datosIniciales != nullptr) {
			   ultimaActualizacion = DateTime::Now;
			   ActualizarGrillaSeguro(datosIniciales);
		   }

		   // =============================================================
		   // PASO 4: Mostrar mensaje de confirmación
		   // =============================================================
		   MessageBox::Show(String::Format("Monitoreo iniciado para Robot ID {0}", robotIdSeleccionado),
			   "Monitoreo Concurrente", MessageBoxButtons::OK, MessageBoxIcon::Information);
	   }

	/// <summary>
	/// Detiene el monitoreo automático
	/// Aborta el hilo secundario y actualiza la UI
	/// </summary>
	   void DetenerMonitoreo() {
		   // Verificar que el monitoreo esté activo
		   if (!monitoreoActivo) return;

		   // =============================================================
		   // PASO 1: Desactivar la bandera de monitoreo
		   // =============================================================
		   monitoreoActivo = false;

		   // =============================================================
		   // PASO 2: Abortar el hilo si está vivo
		   // =============================================================
		   if (hiloMonitoreo != nullptr && hiloMonitoreo->IsAlive) {
			   try {
				   hiloMonitoreo->Abort();  // Solicitar la terminación del hilo
			   }
			   catch (ThreadAbortException^) {
				   // El hilo está siendo abortado, esperar
				   Thread::Sleep(100);
			   }
			   hiloMonitoreo = nullptr;
		   }

		   // =============================================================
		   // PASO 3: Actualizar la interfaz de usuario
		   // =============================================================
		   ActualizarEstadoUI();
		   lblProximoRefresh->Text = "Próxima actualización: -";

		   // =============================================================
		   // PASO 4: Mostrar mensaje de confirmación
		   // =============================================================
		   MessageBox::Show("Monitoreo detenido.", "Monitoreo Concurrente",
			   MessageBoxButtons::OK, MessageBoxIcon::Information);
	   }
	};
}
