#pragma once

#include <vector>
#include <utility>
#include <fstream>
#include <msclr/marshal_cppstd.h>
#include "Person.h"
#include "Database.h"
#include "EditForm.h"

namespace Lab52 {

    using namespace System;
    using namespace System::ComponentModel;
    using namespace System::Collections;
    using namespace System::Windows::Forms;
    using namespace System::Data;
    using namespace System::Drawing;

    public ref class MainForm : public System::Windows::Forms::Form
    {
    public:
        MainForm(void)
        {
            InitializeComponent();
            db = new Database("people.db");
            LoadFromDB();
        }

    protected:
        ~MainForm()
        {
            if (components)
            {
                delete components;
            }
            delete db;
        }

    private:
        System::Windows::Forms::DataGridView^ dataGridView1;
        System::Windows::Forms::Button^ btnAdd;
        System::Windows::Forms::Button^ btnEdit;
        System::Windows::Forms::Button^ btnDelete;
        System::Windows::Forms::Button^ btnSort;
        System::Windows::Forms::Button^ btnExport;
        System::Windows::Forms::Button^ btnImport;

        Database* db;

        System::ComponentModel::Container^ components;

#pragma region Windows Form Designer generated code
        void InitializeComponent(void)
        {
            this->dataGridView1 = (gcnew System::Windows::Forms::DataGridView());
            this->btnAdd = (gcnew System::Windows::Forms::Button());
            this->btnEdit = (gcnew System::Windows::Forms::Button());
            this->btnDelete = (gcnew System::Windows::Forms::Button());
            this->btnSort = (gcnew System::Windows::Forms::Button());
            this->btnExport = (gcnew System::Windows::Forms::Button());
            this->btnImport = (gcnew System::Windows::Forms::Button());
            (cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dataGridView1))->BeginInit();
            this->SuspendLayout();
            // 
            // dataGridView1
            // 
            this->dataGridView1->AllowUserToAddRows = false;
            this->dataGridView1->AllowUserToDeleteRows = false;
            this->dataGridView1->ReadOnly = true;
            this->dataGridView1->SelectionMode = System::Windows::Forms::DataGridViewSelectionMode::FullRowSelect;
            this->dataGridView1->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::AutoSize;
            this->dataGridView1->Columns->Add("colId", "ID");
            this->dataGridView1->Columns->Add("colFirst", "Имя");
            this->dataGridView1->Columns->Add("colLast", "Фамилия");
            this->dataGridView1->Location = System::Drawing::Point(12, 12);
            this->dataGridView1->Name = L"dataGridView1";
            this->dataGridView1->Size = System::Drawing::Size(360, 200);
            this->dataGridView1->TabIndex = 0;
            // 
            // btnAdd
            // 
            this->btnAdd->Location = System::Drawing::Point(390, 12);
            this->btnAdd->Name = L"btnAdd";
            this->btnAdd->Size = System::Drawing::Size(120, 30);
            this->btnAdd->Text = L"Добавить";
            this->btnAdd->UseVisualStyleBackColor = true;
            this->btnAdd->Click += gcnew System::EventHandler(this, &MainForm::btnAdd_Click);
            // 
            // btnDelete
            // 
            this->btnDelete->Location = System::Drawing::Point(390, 47);
            this->btnDelete->Name = L"btnDelete";
            this->btnDelete->Size = System::Drawing::Size(120, 30);
            this->btnDelete->Text = L"Удалить";
            this->btnDelete->UseVisualStyleBackColor = true;
            this->btnDelete->Click += gcnew System::EventHandler(this, &MainForm::btnDelete_Click);
               
            //
            // btnEdit
            this->btnEdit->Location = System::Drawing::Point(390, 82);
            this->btnEdit->Name = L"btnEdit";
            this->btnEdit->Size = System::Drawing::Size(120, 30);
            this->btnEdit->Text = L"Изменить";
            this->btnEdit->UseVisualStyleBackColor = true;
            this->btnEdit->Click += gcnew System::EventHandler(this, &MainForm::btnEdit_Click);
            // 
            // btnSort
            // 
            this->btnSort->Location = System::Drawing::Point(390, 117);
            this->btnSort->Name = L"btnSort";
            this->btnSort->Size = System::Drawing::Size(120, 30);
            this->btnSort->Text = L"Сортировать";
            this->btnSort->UseVisualStyleBackColor = true;
            this->btnSort->Click += gcnew System::EventHandler(this, &MainForm::btnSort_Click);
            // 
            // btnExport
            // 
            this->btnExport->Location = System::Drawing::Point(390, 157);
            this->btnExport->Name = L"btnExport";
            this->btnExport->Size = System::Drawing::Size(120, 30);
            this->btnExport->Text = L"Экспорт";
            this->btnExport->UseVisualStyleBackColor = true;
            this->btnExport->Click += gcnew System::EventHandler(this, &MainForm::btnExport_Click);
            //
            // btnImport
            // 
            this->btnImport->Location = System::Drawing::Point(390, 192);
            this->btnImport->Name = L"btnImport";
            this->btnImport->Size = System::Drawing::Size(120, 30);
            this->btnImport->Text = L"Импорт";
            this->btnImport->UseVisualStyleBackColor = true;
            this->btnImport->Click += gcnew System::EventHandler(this, &MainForm::btnImport_Click);
            // 
            // MainForm
            // 
            this->ClientSize = System::Drawing::Size(530, 230);
            this->Controls->Add(this->btnSort);
            this->Controls->Add(this->btnDelete);
            this->Controls->Add(this->btnEdit);
            this->Controls->Add(this->btnAdd);
            this->Controls->Add(this->btnExport);
            this->Controls->Add(this->btnImport);
            this->Controls->Add(this->dataGridView1);
            this->Text = L"Лабораторная 5 (БД)";
            (cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dataGridView1))->EndInit();
            this->ResumeLayout(false);
        }
#pragma endregion

    private:
        void LoadFromDB()
        {
            dataGridView1->Rows->Clear();
            auto rows = db->getAll();
            for (auto& r : rows)
            {
                dataGridView1->Rows->Add(
                    r.first,
                    gcnew String(r.second.firstName.c_str()),
                    gcnew String(r.second.lastName.c_str())
                );
            }
        }

        System::Void btnAdd_Click(System::Object^ sender, System::EventArgs^ e)
        {
            EditForm^ form = gcnew EditForm();

            if (form->ShowDialog() == System::Windows::Forms::DialogResult::OK)
            {
                System::String^ fn = form->FirstName;
                System::String^ ln = form->LastName;

                db->addPerson(
                    Person(
                        msclr::interop::marshal_as<std::string>(fn),
                        msclr::interop::marshal_as<std::string>(ln)
                    )
                );

                LoadFromDB();
            }
        }


        System::Void btnDelete_Click(System::Object^ sender, System::EventArgs^ e)
        {
            if (dataGridView1->SelectedRows->Count == 0)
            {
                MessageBox::Show("Выберите строку");
                return;
            }
            int id = Convert::ToInt32(dataGridView1->SelectedRows[0]->Cells[0]->Value);
            db->deletePerson(id);
            LoadFromDB();
        }

        System::Void btnEdit_Click(System::Object^ sender, System::EventArgs^ e)
        {
            if (dataGridView1->SelectedRows->Count == 0)
            {
                MessageBox::Show("Выберите запись для редактирования");
                return;
            }

            DataGridViewRow^ row = dataGridView1->SelectedRows[0];

            int id = Convert::ToInt32(row->Cells[0]->Value);
            String^ firstName = row->Cells[1]->Value->ToString();
            String^ lastName = row->Cells[2]->Value->ToString();

            EditForm^ form = gcnew EditForm(firstName, lastName);

            if (form->ShowDialog() == System::Windows::Forms::DialogResult::OK)
            {
                System::String^ fn = form->FirstName;
                System::String^ ln = form->LastName;

                db->updatePerson(
                    id,
                    Person(
                        msclr::interop::marshal_as<std::string>(fn),
                        msclr::interop::marshal_as<std::string>(ln)
                    )
                );

                LoadFromDB();
            }
        }


        System::Void btnSort_Click(System::Object^ sender, System::EventArgs^ e)
        {
            dataGridView1->Sort(dataGridView1->Columns[1], ListSortDirection::Ascending);
        }

        System::Void btnExport_Click(System::Object^ sender, System::EventArgs^ e)
        {
            SaveFileDialog^ dialog = gcnew SaveFileDialog();
            dialog->Filter = "Text files (*.txt)|*.txt";

            if (dialog->ShowDialog() != System::Windows::Forms::DialogResult::OK)
                return;

            std::ofstream file(msclr::interop::marshal_as<std::string>(dialog->FileName));

            if (!file.is_open())
            {
                MessageBox::Show("Не удалось открыть файл");
                return;
            }

            auto people = db->getAllPersons();

            for (const auto& p : people)
            {
                file << p.firstName << ";" << p.lastName << std::endl;
            }

            file.close();

            MessageBox::Show("Экспорт выполнен");
        }

        System::Void btnImport_Click(System::Object^ sender, System::EventArgs^ e)
        {
            OpenFileDialog^ dialog = gcnew OpenFileDialog();
            dialog->Filter = "Text files (*.txt)|*.txt";

            if (dialog->ShowDialog() != System::Windows::Forms::DialogResult::OK)
                return;

            std::ifstream file(msclr::interop::marshal_as<std::string>(dialog->FileName));

            if (!file.is_open())
            {
                MessageBox::Show("Не удалось открыть файл");
                return;
            }

            std::string line;

            while (std::getline(file, line))
            {
                size_t pos = line.find(';');
                if (pos == std::string::npos) continue;

                std::string fn = line.substr(0, pos);
                std::string ln = line.substr(pos + 1);

                if (fn.empty() || ln.empty()) continue;

                db->addPerson(Person(fn, ln));
            }

            file.close();
            LoadFromDB();
            MessageBox::Show("Импорт выполнен");
        }
    };

}
