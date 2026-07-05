#pragma once

namespace SGELProdAutomView {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Collections::Generic;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;
	using namespace System::Threading;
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
			// Inicializar variables de trabajo
			InicializarFormulario();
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
		RobotController^ robotController;
		Thread^ hiloMonitoreo;
		bool monitoreoActivo;
		int robotIdSeleccionado;
		int segundosProximoRefresh;
		DateTime ultimaActualizacion;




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

		// Random para intervalos
		static Random^ random = gcnew Random();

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
		
	}
	private: System::Void btnConsultaManual_Click(System::Object^ sender, System::EventArgs^ e) {
		if (cmbUnidadRobotica->SelectedIndex == -1) {
			MessageBox::Show("Seleccione un robot para consultar.", "Aviso",
				MessageBoxButtons::OK, MessageBoxIcon::Information);
			return;
		}

		Object^ item = cmbUnidadRobotica->SelectedItem;
		if (item != nullptr) {
			String^ sRobotId = cmbUnidadRobotica->SelectedValue->ToString();
			int robotId = Int32::Parse(sRobotId);
			List<TelemetriaProduccion^>^ datos = ConsultarTelemetria(robotId);
			if (datos != nullptr) {
				ultimaActualizacion = DateTime::Now;
				ActualizarGrillaSeguro(datos);
			}
		}
	}
private: System::Void btnIniciarMonitoreo_Click(System::Object^ sender, System::EventArgs^ e) {
	IniciarMonitoreo();
}
private: System::Void btnDetenerMonitoreo_Click(System::Object^ sender, System::EventArgs^ e) {
	DetenerMonitoreo();
}
private: System::Void frmMonitoreoTelemetria_FormClosing(System::Object^ sender, System::Windows::Forms::FormClosingEventArgs^ e) {
	DetenerMonitoreo();
}


	   // =====================================================================
		// INICIALIZACIÓN
		// =====================================================================
	   void InicializarFormulario() {
		   robotController = gcnew RobotController();
		   monitoreoActivo = false;
		   hiloMonitoreo = nullptr;
		   robotIdSeleccionado = 0;
		   segundosProximoRefresh = 5;
		   ultimaActualizacion = DateTime::Now;

		   // Cargar robots en el ComboBox
		   CargarRobots();
		   ActualizarEstadoUI();
	   }

	   void CargarRobots() {
		   try {
			   // Cargar datos iniciales si hay un robot seleccionado
		//Paso 1: Listamos las Unidades Roboticas desde BD
			   RobotController^ robotController = gcnew  RobotController();
			   List<UnidadRobotica^>^ listaUnidadRobotica = robotController->ObtenerTodosRobots();
			   //Paso 2: Cargamos los tipos de robot en el ComboBox cmbTipoRobot, mostrando el nombre pero manteniendo el ID como valor
			   List<KeyValuePair<String^, String^>>^ items = gcnew List<KeyValuePair<String^, String^>>();
			   for each (UnidadRobotica ^ obj in listaUnidadRobotica) {
				   //Paso 3: Agregamos cada tipo de robot a la lista de items para el ComboBox, utilizando el ID como clave y el nombre como valor
				   int robotId = obj->getRobotId();
				   String^ alias = obj->getAlias();
				   // Agregar el tipo de robot a la lista de items para el ComboBox
				   items->Add(KeyValuePair<String^, String^>(robotId.ToString(), alias));
			   }
			   // Configurar el ComboBox para mostrar el nombre pero mantener el ID como valor
			   cmbUnidadRobotica->DataSource = items;
			   cmbUnidadRobotica->DisplayMember = "Value"; // muestra el nombre
			   cmbUnidadRobotica->ValueMember = "Key";     // mantiene el ID como valor
			   cmbUnidadRobotica->SelectedIndex = -1;      // opcional: sin selección inicial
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
		// MÉTODOS DE ACTUALIZACIÓN DE UI
		// =====================================================================
	   void ActualizarEstadoUI() {
		   bool hayRobotSeleccionado = (cmbUnidadRobotica->SelectedIndex != -1);
		   btnConsultaManual->Enabled = hayRobotSeleccionado && !monitoreoActivo;
		   btnIniciarMonitoreo->Enabled = hayRobotSeleccionado && !monitoreoActivo;
		   btnDetenerMonitoreo->Enabled = monitoreoActivo;
		   cmbUnidadRobotica->Enabled = !monitoreoActivo;

		   lblEstadoHilo->Text = monitoreoActivo ? "[-] ACTIVO" : "[X] DETENIDO";
		   lblEstadoHilo->ForeColor = monitoreoActivo ? Color::Green : Color::Red;
	   }

	   void ActualizarInformacionUI(int totalRegistros) {
		   lblTotalRegistros->Text = String::Format("Total registros: {0}", totalRegistros);
		   lblUltimaActualizacion->Text = String::Format("Última actualización: {0:HH:mm:ss}", ultimaActualizacion);
		   lblProximoRefresh->Text = String::Format("Próxima actualización: {0}s", segundosProximoRefresh);
	   }

	   // =====================================================================
		// MÉTODO SEGURO PARA ACTUALIZAR EL DataGridView DESDE EL HILO
		// =====================================================================
	   void ActualizarGrillaSeguro(List<TelemetriaProduccion^>^ listaTelemetria) {
		   // Verificar si se necesita invocar desde el hilo principal
		   if (this->InvokeRequired) {
			   // Delegar al hilo principal usando Invoke
			   Action<List<TelemetriaProduccion^>^>^ actualizar =
				   gcnew Action<List<TelemetriaProduccion^>^>(this, &frmMonitoreoTelemetria::ActualizarGrillaSeguro);
			   this->Invoke(actualizar, listaTelemetria);
			   return;
		   }

		   // Esta parte se ejecuta en el hilo principal (UI Thread)
		   try {
			   dgvTelemetria->Rows->Clear();

			   if (listaTelemetria != nullptr && listaTelemetria->Count > 0) {
				   for each (TelemetriaProduccion ^ telemetria in listaTelemetria) {
					   array<String^>^ fila = gcnew array<String^>(4);
					   fila[0] = telemetria->getTelemetriaId().ToString();
					   fila[1] = telemetria->getCodigoLote();
					   fila[2] = telemetria->getCantidadProcesada().ToString();
					   fila[3] = telemetria->ObtenerFechaFormateada();
					   dgvTelemetria->Rows->Add(fila);
				   }
			   }

			   ActualizarInformacionUI(listaTelemetria != nullptr ? listaTelemetria->Count : 0);
		   }
		   catch (Exception^ ex) {
			   Console::WriteLine("Error al actualizar grilla: " + ex->Message);
		   }
	   }

	   // =====================================================================
	   // MÉTODO DE CONSULTA DE TELEMETRÍA (Thread-Safe)
	   // =====================================================================
	   List<TelemetriaProduccion^>^ ConsultarTelemetria(int robotId) {
		   try {
			   return robotController->ConsultarTelemetriaProduccion(robotId);
		   }
		   catch (Exception^ ex) {
			   Console::WriteLine("Error en ConsultarTelemetria: " + ex->Message);
			   return gcnew List<TelemetriaProduccion^>();
		   }
	   }

	   // =====================================================================
	   // MÉTODO DEL HILO SECUNDARIO
	   // =====================================================================
	   void ThreadMonitoreo() {
		   // Obtener el RobotId antes de iniciar el hilo
		   int robotIdLocal = robotIdSeleccionado;

		   while (monitoreoActivo) {
			   try {
				   // 1. Generar intervalo aleatorio entre 3 y 10 segundos
				   int intervalo = random->Next(3, 11);
				   segundosProximoRefresh = intervalo;

				   // 2. Actualizar la UI con el próximo intervalo
				   //    SOLICITA al hilo principal que ejecute este método  
				   /*
				   * this->Invoke()
				   * Método del formulario que ejecuta el delegado en el hilo principal (UI Thread). 
				     Es el mecanismo seguro para actualizar controles desde hilos secundarios.

					 gcnew Action(...)
					 Crea un delegado (tipo Action) que encapsula un método. 
					 Action es un delegado predefinido que no retorna valor y no recibe parámetros.

					 &frmMonitoreoTelemetria::ActualizarProximoRefresh
					 Es la dirección del método que se va a ejecutar. 
					 Es un puntero a función miembro (member function pointer).
				   */
				   this->Invoke(gcnew Action(this, &frmMonitoreoTelemetria::ActualizarProximoRefresh));

				   // 3. Esperar el intervalo (sin bloquear la UI)
				   for (int i = 0; i < intervalo && monitoreoActivo; i++) {
					   Thread::Sleep(1000);
				   }

				   // 4. Verificar si aún debe continuar
				   if (!monitoreoActivo) break;

				   // 5. Consultar la telemetría
				   List<TelemetriaProduccion^>^ datos = ConsultarTelemetria(robotIdLocal);

				   // 6. Actualizar la grilla de forma segura
				   if (datos != nullptr) {
					   ultimaActualizacion = DateTime::Now;
					   ActualizarGrillaSeguro(datos);
				   }

				   // 7. Actualizar estado en UI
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

		   // Marcar que el hilo ha terminado
		   monitoreoActivo = false;
		   this->Invoke(gcnew Action(this, &frmMonitoreoTelemetria::ActualizarEstadoUI));
	   }

	   // =====================================================================
	   // MÉTODOS AUXILIARES PARA INVOKE
	   // =====================================================================
	   void ActualizarProximoRefresh() {
		   lblProximoRefresh->Text = String::Format("Próxima actualización: {0}s", segundosProximoRefresh);
	   }

	   void ActualizarEstadoHilo() {
		   lblEstadoHilo->Text = "[-] ACTIVO";
		   lblEstadoHilo->ForeColor = Color::Green;
	   }

	   // =====================================================================
	   // MÉTODOS DE CONTROL DEL MONITOREO
	   // =====================================================================
	   void IniciarMonitoreo() {
		   if (monitoreoActivo) return;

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

		   monitoreoActivo = true;
		   ActualizarEstadoUI();

		   // Crear y lanzar el hilo secundario
		   hiloMonitoreo = gcnew Thread(gcnew ThreadStart(this, &frmMonitoreoTelemetria::ThreadMonitoreo));
		   hiloMonitoreo->IsBackground = true;  // Permite que termine al cerrar la app
		   hiloMonitoreo->Start();

		   // Consulta inicial inmediata
		   List<TelemetriaProduccion^>^ datosIniciales = ConsultarTelemetria(robotIdSeleccionado);
		   if (datosIniciales != nullptr) {
			   ultimaActualizacion = DateTime::Now;
			   ActualizarGrillaSeguro(datosIniciales);
		   }

		   // Mostrar mensaje de inicio
		   MessageBox::Show(String::Format("Monitoreo iniciado para Robot ID {0}", robotIdSeleccionado),
			   "Monitoreo Concurrente", MessageBoxButtons::OK, MessageBoxIcon::Information);
	   }

	   void DetenerMonitoreo() {
		   if (!monitoreoActivo) return;

		   monitoreoActivo = false;

		   // Esperar que el hilo termine (con timeout)
		   if (hiloMonitoreo != nullptr && hiloMonitoreo->IsAlive) {
			   // Intentar abortar el hilo si no termina
			   try {
				   hiloMonitoreo->Abort();
			   }
			   catch (ThreadAbortException^) {
				   // Esperar que el hilo termine
				   Thread::Sleep(100);
			   }
			   hiloMonitoreo = nullptr;
		   }

		   ActualizarEstadoUI();
		   lblProximoRefresh->Text = "Próxima actualización: -";

		   MessageBox::Show("Monitoreo detenido.", "Monitoreo Concurrente",
			   MessageBoxButtons::OK, MessageBoxIcon::Information);
	   }
	};
}
