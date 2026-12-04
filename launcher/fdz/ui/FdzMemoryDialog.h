// SPDX-License-Identifier: GPL-3.0-only
/*
 *  FDZ Launcher - memoria (RAM) de un modpack cerrado
 *
 *  Los modpacks de FDZ no se pueden editar (ver InstancePageProvider), pero el jugador sí puede ajustar
 *  la RAM: esta ventanita cambia el máximo de la instancia entre el mínimo que fija el pack y la RAM del PC.
 *  Si la cambia, queda como elegida por el jugador ("FdzRamElegida") y la recomendada del pack ya no se le aplica;
 *  "Usar la recomendada" lo deshace.
 */

#pragma once

#include <QDialog>

class BaseInstance;
class FdzMemoryInput;

class FdzMemoryDialog : public QDialog {
    Q_OBJECT
   public:
    FdzMemoryDialog(BaseInstance* instance, QWidget* parent);

    /** Abre la ventana para `instance`. */
    static void edit(BaseInstance* instance, QWidget* parent);

   private:
    void save();
    void useRecommended();

    BaseInstance* m_instance;
    FdzMemoryInput* m_maxMemory = nullptr;
    int m_initialMb = 0;
    int m_storedMb = 0;  // el valor guardado antes de abrir (puede estar fuera de rango)
    int m_packMinMb = 0;
    int m_recommendedMb = 0;
};
