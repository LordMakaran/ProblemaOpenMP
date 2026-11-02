using System;
using System.Collections.Generic;
using System.ComponentModel;
using System.Data;
using System.Drawing;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using System.Windows.Forms;

namespace Reminder
{
    public partial class Form1 : Form
    {
        private DateTime targetTime;
        private string reminderText;
        private bool reminderActive;

        public Form1()
        {
            InitializeComponent();

            timer.Stop();

            FormClosing += Form1_FormClosing;

            btnSet.Enabled = true;
            lblStatus.Text = "Напоминание не установлено";
        }

        private void btnSet_Click(object sender, EventArgs e)
        {
            string text = txtReminder.Text.Trim();

            if (string.IsNullOrEmpty(text))
            {
                MessageBox.Show(
                    "Введите текст напоминания.",
                    "Ошибка",
                    MessageBoxButtons.OK,
                    MessageBoxIcon.Warning);
                return;
            }

            DateTime selectedTime = DateTime.Today.Add(timePicker.Value.TimeOfDay);

            // Не разрешаем устанавливать напоминание на уже прошедшее время.
            // Если выбрана текущая минута, напоминание сработает сразу.
            if (selectedTime.AddMinutes(1) <= DateTime.Now)
            {
                MessageBox.Show(
                    "Указанное время уже прошло. Выберите будущее время.",
                    "Ошибка",
                    MessageBoxButtons.OK,
                    MessageBoxIcon.Warning);
                return;
            }

            targetTime = selectedTime;
            reminderText = text;
            reminderActive = true;

            timer.Start();
            btnSet.Enabled = false;
            lblStatus.Text = $"Напоминание установлено на {targetTime:HH:mm}";
        }

        private void timer_Tick(object sender, EventArgs e)
        {
            if (!reminderActive)
                return;

            DateTime now = DateTime.Now;

            if (now >= targetTime && now < targetTime.AddMinutes(1))
            {
                timer.Stop();
                reminderActive = false;
                btnSet.Enabled = true;
                lblStatus.Text = "Напоминание сработало.";

                MessageBox.Show(
                    reminderText,
                    "Напоминание!",
                    MessageBoxButtons.OK,
                    MessageBoxIcon.Information);
            }
            else if (now >= targetTime.AddMinutes(1))
            {
                timer.Stop();
                reminderActive = false;
                btnSet.Enabled = true;
                lblStatus.Text = "Время напоминания прошло (пропущено).";
            }
        }

        private void Form1_FormClosing(object sender, FormClosingEventArgs e)
        {
            timer.Stop();
        }
    }
}
