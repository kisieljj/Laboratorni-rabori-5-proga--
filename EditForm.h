#pragma once

namespace Lab52 {

    using namespace System;
    using namespace System::Windows::Forms;
    using namespace System::Drawing;

    public ref class EditForm : public Form
    {
    public:
        String^ FirstName;
        String^ LastName;

        // Конструктор для добавления
        EditForm()
        {
            InitializeComponent();
            this->Text = "Добавить человека";
            btnOk->Text = "Добавить";
        }

        // Конструктор для редактирования
        EditForm(String^ firstName, String^ lastName)
        {
            InitializeComponent();
            this->Text = "Редактировать человека";
            btnOk->Text = "Сохранить";
            txtFirst->Text = firstName;
            txtLast->Text = lastName;
        }

    private:
        TextBox^ txtFirst;
        TextBox^ txtLast;
        Button^ btnOk;
        Button^ btnCancel;

        void InitializeComponent()
        {
            this->Size = Drawing::Size(300, 180);

            Label^ lbl1 = gcnew Label();
            lbl1->Text = "Имя:";
            lbl1->Location = Point(10, 20);

            Label^ lbl2 = gcnew Label();
            lbl2->Text = "Фамилия:";
            lbl2->Location = Point(10, 60);

            txtFirst = gcnew TextBox();
            txtFirst->Location = Point(180, 20);
            txtFirst->Width = 90;
            txtFirst->Padding = System::Windows::Forms::Padding(0);
            txtFirst->TextAlign = HorizontalAlignment::Left;

            txtLast = gcnew TextBox();
            txtLast->Location = Point(180, 60);
            txtLast->Width = 90;

            btnOk = gcnew Button();
            btnOk->Location = Point(40, 100);
            btnOk->Text = "OK";
            btnOk->Click += gcnew EventHandler(this, &EditForm::btnOk_Click);

            btnCancel = gcnew Button(); 
            btnCancel->Location = Point(150, 100);
            btnCancel->Text = "Отмена";
            btnCancel->Click += gcnew EventHandler(this, &EditForm::btnCancel_Click);

            this->Controls->Add(lbl1);
            this->Controls->Add(lbl2);
            this->Controls->Add(txtFirst);
            this->Controls->Add(txtLast);
            this->Controls->Add(btnOk);
            this->Controls->Add(btnCancel);
        }

        void btnOk_Click(Object^ sender, EventArgs^ e)
        {
            if (txtFirst->Text->Length == 0 || txtLast->Text->Length == 0)
            {
                MessageBox::Show("Все поля должны быть заполнены");
                return;
            }

            FirstName = txtFirst->Text;
            LastName = txtLast->Text;
            this->DialogResult = System::Windows::Forms::DialogResult::OK;
            this->Close();
        }

        void btnCancel_Click(Object^ sender, EventArgs^ e)
        {
            this->DialogResult = System::Windows::Forms::DialogResult::Cancel;
            this->Close();
        }
    };

}
