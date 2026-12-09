//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// ***** Print ***** /////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
 
void Print()
{   
     lcd.noCursor();
     if      (err_0_flag == true)
   {
      lcd.setCursor(0, 0);
      lcd.print("      BHИMAHИE      ");
      lcd.setCursor(0, 1);
      lcd.print("Установите джойстик ");
      lcd.setCursor(0, 2);
      lcd.print("   в нейтральное    "); 
      lcd.setCursor(0, 3);
      lcd.print("     положение      ");
      return;   
   } 
  
   if      (err_1_flag == true)
   {
      lcd.setCursor(0, 0);
      lcd.print(" BHИMAHИE:          ");
      lcd.setCursor(0, 1);
      lcd.print("                    ");
      lcd.setCursor(0, 2);
      lcd.print("   УСТАНОВИТЕ УПОРЫ!"); 
      lcd.setCursor(0, 3);
      lcd.print("                    ");
      return;   
   }
   else if (err_2_flag == true)
   {
      lcd.setCursor(0, 0);
      lcd.print(" BHИMAHИE:          ");
      lcd.setCursor(0, 1);     
      lcd.print("                    ");
      lcd.setCursor(0, 2);
      lcd.print("УСТАНОВИТЕ СУППОРТ  ");
      lcd.setCursor(0, 3);
      lcd.print(" В ИСХОДНУЮ ПОЗИЦИЮ!");      
      return;   
   }
   else if (Complete_flag == true)
   {
      lcd.setCursor(0, 0);
      lcd.print("                    ");
      lcd.setCursor(0, 1);     
      lcd.print("OПEPAЦИЯ 3ABEPШEHA! ");
      lcd.setCursor(0, 2);
      lcd.print("                    ");
      lcd.setCursor(0, 3);
      lcd.print("                    ");       
      return;   
   }  
   else if (isPausedAfterStep == true)
   {
      lcd.setCursor(0, 0);
      lcd.print("       ПАУЗА        ");
      lcd.setCursor(0, 1);     
      lcd.print("  для продолжения   ");
      lcd.setCursor(0, 2);
      lcd.print("  нажмите верхнюю   ");
      lcd.setCursor(0, 3);
      lcd.print("   кнопку меню \3    ");       
      return;   
   }   
     
     if ((Mode == Mode_Feed    && SelectMenu == 3) || 
         (Mode == Mode_Cone_L  && SelectMenu == 3) ||
         (Mode == Mode_Cone_R  && SelectMenu == 3) || 
         (Mode == Mode_aFeed   && SelectMenu == 3) || 
         (Mode == Mode_Sphere  && SelectMenu == 3) ||
         (Mode == Mode_Thread  && SelectMenu == 3))
   {
         lcd.setCursor(0, 0);
         lcd.print("   Ввод диаметра    ");
         lcd.setCursor(0, 1);
         lcd.print("    заготовки       ");
         lcd.setCursor(0, 2);
         lcd.print("\3\4                  ");
         lcd.setCursor(0, 3);
         if (MSize_X_mm <= 0)
         lcd.print(" Диаметр    ");
         else 
         lcd.print(" Диаметр   -"); 
         snprintf(LCD_Row_7, 7, "%3ld.%02d", abs(MSize_X_mm/100), abs(MSize_X_mm%100));
         lcd.print(LCD_Row_7);
         lcd.print("мм");  
     }
     ////////////////////////дистанционные лимиты/////////////////////////////////
     if ((Mode == Mode_Feed      && SelectMenu == 4) || 
         (Mode == Mode_Cone_L    && SelectMenu == 4) ||
         (Mode == Mode_Cone_R    && SelectMenu == 4) || 
         (Mode == Mode_aFeed     && SelectMenu == 4) || 
         (Mode == Mode_Thread    && SelectMenu == 4))
        {
         lcd.setCursor(0, 0);
          lcd.print("ДИСТАНЦИОННЫЕ ЛИМИТЫ");
          lcd.setCursor(0, 1);
          lcd.print("                    ");
          lcd.setCursor(0, 2); 
          lcd.print("Расстояние          "); 
          lcd.setCursor(0, 3);
          lcd.print("до лимита: ");
          snprintf(LCD_Row_8, sizeof(LCD_Row_8), "%3ld.%03d", (Distance_mm/2)/1000, (Distance_mm/2)%1000);  
          lcd.print(LCD_Row_8);
          lcd.setCursor(18, 3);
          lcd.print("mm");
        }

     //////////////////////////выбор угла/////////////////////////////////////
     if ((Mode == Mode_Cone_L && SelectMenu == 5) || (Mode == Mode_Cone_R && SelectMenu == 5))
        {
         lcd.setCursor(0, 0);
         //lcd.print(" ПРОИЗВОЛЬНЫЙ УГОЛ  ");
         lcd.print(" ПРОИЗВОЛЬНЫЙ УГОЛ "); //для отладки
         lcd.setCursor(19, 0); //для отладки
         lcd.print (presetUgol); //для отладки
         lcd.setCursor(0, 1);
         //lcd.print("                    ");
         lcd.print(" относительно оси Z ");
         lcd.setCursor(0, 2);
         lcd.print("      ");
         lcd.setCursor(6, 2);
         // Формируем строку XX.XXXX
         char buf[9];
         long v = tUgol_Z;
         int d5 = (v / 100000) % 10;
         int d4 = (v / 10000)  % 10;
         int d3 = (v / 1000)   % 10;
         int d2 = (v / 100)    % 10;
         int d1 = (v / 10)     % 10;
         int d0 = (v / 1)      % 10;
         snprintf(buf, 8, "%d%d.%d%d%d%d", d5, d4, d3, d2, d1, d0);
         lcd.print(buf);
         // Расчёт позиции курсора (для дисплея 20 символов)
         int cursorCol = 6;
         switch (cursorPos) 
         {
          case 5: cursorCol += 0; break; // Первая цифра
          case 4: cursorCol += 1; break;
          case 3: cursorCol += 3; break; // После точки
          case 2: cursorCol += 4; break;
          case 1: cursorCol += 5; break;
          case 0: cursorCol += 6; break; // Последняя цифра  
         }  
         
         lcd.setCursor(13, 2);
         lcd.print("\5      ");
         lcd.setCursor(0, 3);
         lcd.print("         "); //закомментировать для отладки
         //snprintf(LCD_Row_2, 10, "s%03dm%04d", V_Cs_Div, V_Cm_Div); //ТОЛЬКО ДЛЯ ОТЛАДКИ
         //snprintf(LCD_Row_2, 10, "s%03dm%04d", F_V_Cs_Div, F_V_Cm_Div); //ТОЛЬКО ДЛЯ ОТЛАДКИ
         //lcd.print(LCD_Row_2);     //ТОЛЬКО ДЛЯ ОТЛАДКИ
         lcd.setCursor(9, 3);
         if ((presetUgol == 1 && V_Cs_Div > 0) || (presetUgol == 2 && F_V_Cs_Div > 0))         lcd.print("    ВКЛ    ");
         else if (presetUgol == 0)   lcd.print("    ВЫКЛ   ");
         else if ((presetUgol == 1 && V_Cs_Div == 0) || (presetUgol == 2 && F_V_Cs_Div == 0))      lcd.print(" Невозможен");
         lcd.setCursor(cursorCol, 2);
         lcd.cursor();
        }

     /////////////////////////////////         Линейка     ////////////////////////////////////////////
     if ((Mode == Mode_Feed      && SelectMenu == 1) || 
         (Mode == Mode_Cone_L    && SelectMenu == 1) ||
         (Mode == Mode_Cone_R    && SelectMenu == 1 && Sub_Mode_Cone != Sub_Mode_Cone_Int) || 
         (Mode == Mode_aFeed     && SelectMenu == 1) || 
         (Mode == Mode_Sphere    && SelectMenu == 1) ||
         (Mode == Mode_Thread    && SelectMenu == 1))
       {
         lcd.setCursor(0, 1);
         if (MSize_X_mm <= 0)
         snprintf(LCD_Row_7, 20, "\6 %2ld.%02d", abs(MSize_X_mm/100), abs(MSize_X_mm%100));
         else 
         snprintf(LCD_Row_7, 20, "\6-%2ld.%02d", abs(MSize_X_mm/100), abs(MSize_X_mm%100));
         lcd.print(LCD_Row_7);
         lcd.print(" ");

         lcd.setCursor(0, 2);
         if (Size_X_mm <= 0)
         snprintf(LCD_Row_6, 20, "X %2ld.%02d", abs(Size_X_mm/100), abs(Size_X_mm%100)); //закомментировать для отладки
         //snprintf(LCD_Row_6, 20, "X %5ld", abs(X_pos)); //***только для отладки
         else 
         snprintf(LCD_Row_6, 20, "X-%2ld.%02d", abs(Size_X_mm/100), abs(Size_X_mm%100)); //закомментировать для отладки
         //snprintf(LCD_Row_6, 20, "X-%5ld", abs(X_pos)); //***только для отладки
         lcd.print(LCD_Row_6);
         lcd.print(" ");
                  
         lcd.setCursor(0, 3);
         if (Size_Z_mm <= 0)
         snprintf(LCD_Row_5, 20, "Z %2ld.%02d", abs(Size_Z_mm/100), abs(Size_Z_mm%100)); //закомментировать для отладки
         //snprintf(LCD_Row_5, 20, "Z %5ld", abs(Z_pos*2)); //***только для отладки
         else 
         snprintf(LCD_Row_5, 20, "Z-%2ld.%02d", abs(Size_Z_mm/100), abs(Size_Z_mm%100)); //закомментировать для отладки
         //snprintf(LCD_Row_5, 20, "Z-%5ld", abs(Z_pos*2)); //***только для отладки
         lcd.print(LCD_Row_5);
         lcd.print(" "); 
   }
//================================    РЕЗЬБА   ===========================================================================================================================================

   if (Mode == Mode_Thread)
   { 
    if (SelectMenu == 1)
     {
      lcd.setCursor(0, 0);
      if (Kzr == 1)  lcd.print("1");  //1-метрическая резьба
      else if (Kzr == 2)  lcd.print("2"); //2 - дюймовая резьба с профилем 55 град
      else if (Kzr == 3)  lcd.print("3"); //3 - дюймовая резьба с профилем 60 град
      else if (Kzr == 4)  lcd.print("4"); //4- трапецеидальная резьба  
      lcd.setCursor(1, 0);
      if (Sub_Mode_Thread == Sub_Mode_Thread_Man) lcd.print("Pyчн");
      else if (Sub_Mode_Thread == Sub_Mode_Thread_Int) lcd.print("Внут");
      else if (Sub_Mode_Thread ==  Sub_Mode_Thread_Ext) lcd.print("Внеш");

      if ((Ph > 1) && (ConL_Thr_flag == false || ConR_Thr_flag == false)) //для многозаходной резьбы
       {
        lcd.setCursor(5, 0);
        lcd.print("       Pезьба ");  
        lcd.setCursor(18, 0);
        snprintf(LCD_Row_4, 3, "%2d", Gewinde_flag);
        lcd.print(LCD_Row_4);
       }
      else if (ConL_Thr_flag == true && Ph == 1) //для <конической
       {
        lcd.setCursor(5, 0);
        lcd.print("<");
        lcd.setCursor(6, 0);
        if (presetUgol == 0)
         {
          snprintf(LCD_Row_1, sizeof(LCD_Row_1), "   %-4.4s ", Cone_Info[Cone_Step].Cone_Print);
          lcd.print(LCD_Row_1);
         }
        else 
         {
          int whole = (int)(tUgol_Z / 10000);      // целая часть градусов
          int frac  = (int)(tUgol_Z % 10000);     // дробная чать градусов (десятитысячные)
          snprintf(LCD_Row_1, 9, "%02d.%04d\5", whole, frac);
          lcd.print(LCD_Row_1);
         }
        lcd.setCursor(14, 0);
        lcd.print("Pезьба");
       }
      else if (ConR_Thr_flag == true && Ph == 1) //для >конической
       {
        lcd.setCursor(5, 0);
        lcd.print(">");
        lcd.setCursor(6, 0);
        if (presetUgol == 0)
         {
          snprintf(LCD_Row_1, sizeof(LCD_Row_1), "   %-4.4s ", Cone_Info[Cone_Step].Cone_Print);
          lcd.print(LCD_Row_1);
         }
        else 
         {
          int whole = (int)(tUgol_Z / 10000);      // целая часть градусов
          int frac  = (int)(tUgol_Z % 10000);     // дробная чаcть градусов (десятитысячные)
          snprintf(LCD_Row_1, 9, "%02d.%04d\5", whole, frac);
          lcd.print(LCD_Row_1);
         }
        lcd.setCursor(14, 0); 
        lcd.print("Pезьба");
       }
      else //обычная однозаходная НЕконусная резьба
       {
        lcd.setCursor(5, 0);
        lcd.print("       Pезьба  ");
       }

      lcd.setCursor(8, 1);
      lcd.print(" Шаг: "); 
      lcd.setCursor(14, 1);       
      snprintf(LCD_Row_2, 7, "%s", Thread_Info[Thread_Step].Thread_Print);  
      lcd.print(LCD_Row_2);

      lcd.setCursor(8, 2);
      lcd.print(" Циклов:  ");
      lcd.setCursor(18, 2);
      snprintf(LCD_Row_3, 3, "%2d", (Thread_Info[Thread_Step].Pass - Pass_Nr+1 + PASS_FINISH + Pass_Fin) + Thr_Pass_Summ );
      lcd.print(LCD_Row_3);
                      
      if (Ph >1) //для многозаходной
       {
        int Thstep_mm = Thread_Info[Thread_Step].Step * 100 * Ph;  
        lcd.setCursor(8, 3); 
        lcd.print(" Ход: "); 
        snprintf(LCD_Row_8, 5, "%1d.%02d", Thstep_mm/100, Thstep_mm%100);
        lcd.print(LCD_Row_8);
        lcd.print("мм");  
       }
      else //для однозаходной
       { 
        lcd.setCursor(8, 3);
        lcd.print(" Об/мин: "); 
        snprintf(LCD_Row_9, 4, "%3d", Thread_Info[Thread_Step].Limit_Print); 
        lcd.print(LCD_Row_9);
       }
      }
      
         else if (SelectMenu == 2) 
         {
             int Thstep_mm = Thread_Info[Thread_Step].Step * 100 * Ph;  
             lcd.setCursor(0, 0);                            
             lcd.print("Чист проходов: \1\2 "); 
             snprintf(LCD_Row_3, 3, "%2d", PASS_FINISH + Pass_Fin);
             lcd.print(LCD_Row_3);
             lcd.setCursor(0, 1);
             lcd.print("Колич заходов: \3\4 ");
             snprintf(LCD_Row_4, 3, "%2d", Ph);
             lcd.print(LCD_Row_4);
             lcd.setCursor(0, 2); 
             lcd.print("Ход резьбы:   "); 
             snprintf(LCD_Row_5, 5, "%1d.%02d", Thstep_mm/100, Thstep_mm%100);
             lcd.print(LCD_Row_5);
             lcd.print("мм"); 
             lcd.setCursor(0, 3);
             lcd.print("Шаг резьбы:   ");        
             snprintf(LCD_Row_6, 7, "%s", Thread_Info[Thread_Step].Thread_Print);  
             lcd.print(LCD_Row_6);
    
          }
       }
   
//================================    ПОДАЧА СИНХРОННАЯ   ===========================================================================================================================================
  
   else if (Mode == Mode_Feed)
   {  
          if (SelectMenu == 1)
           {  
       if  (OTSKOK_Z < REBOUND_Z || TENSION_Z > 1)  
           {
            lcd.setCursor(8, 0);
            lcd.print("\2  Синхрон *");}
            else{
            lcd.setCursor(8, 0);
            lcd.print("\2  Синхрон  ");          
            }
            lcd.setCursor(8, 1);      
            lcd.print(" Подача:");
            snprintf(LCD_Row_2, 5, "%1d.%02d", Feed_mm/100, Feed_mm%100);
            lcd.print(LCD_Row_2);
            lcd.setCursor(8, 2);
            lcd.print(" Циклов:  ");
            lcd.setCursor(8, 3); 
            lcd.print(" Съём \6:");
            snprintf(LCD_Row_4, 5, "%1d.%02d", Ap/100, Ap%100);
            lcd.print(LCD_Row_4); 
                  
      switch(Sub_Mode_Feed)
      {
        case Sub_Mode_Feed_Int:
             lcd.setCursor(0, 0);      
             lcd.print(" Внутр  ");
             lcd.setCursor(18, 2);
             snprintf(LCD_Row_3, 3, "%2d", Pass_Total-Pass_Nr+1);
             lcd.print(LCD_Row_3);     
             break;
        case Sub_Mode_Feed_Man:             
             lcd.setCursor(0, 0);      
             lcd.print(" Ручной ");
             lcd.setCursor(18, 2);
             snprintf(LCD_Row_3, 3, "%2d", Pass_Total);
             lcd.print(LCD_Row_3);            
             break;
        case Sub_Mode_Feed_Ext:
             lcd.setCursor(0, 0);      
             lcd.print(" Наружн ");
             lcd.setCursor(18, 2);
             snprintf(LCD_Row_3, 3, "%2d", Pass_Total-Pass_Nr+1);
             lcd.print(LCD_Row_3);           
             break;
            }                    
         }
              else if (SelectMenu == 2){
              lcd.setCursor(0, 0);
              lcd.print("Отскок Z: \1\2");
              snprintf(LCD_Row_8, 16, " %2ld.%02dmm", abs(OTSKOK_Z_mm/100), abs(OTSKOK_Z_mm%100));
              lcd.print(LCD_Row_8);  
              lcd.setCursor(0, 1);
              lcd.print("                    ");
              lcd.setCursor(0, 2);
              lcd.print("Ослабление \3        ");
              lcd.setCursor(0, 3);
              lcd.print("натяга Z:  \4"); 
              snprintf(LCD_Row_9, 16, " %2ld.%02dmm", abs(TENSION_Z_mm/100), abs(TENSION_Z_mm%100));
              lcd.print(LCD_Row_9);
     }
   }
   
//================================    ПОДАЧА АСИНХРОННАЯ    ===========================================================================================================================================

   else if (Mode == Mode_aFeed)
   {   
          if (SelectMenu == 1) 
           {
            lcd.setCursor(8, 0);
            lcd.print("\2  Асинхрон ");
            lcd.setCursor(8, 1);      
            lcd.print(" Подача: ");
            snprintf(LCD_Row_2, 4, "%3d", aFeed_mm);
            lcd.print(LCD_Row_2);
            lcd.setCursor(8, 2);
            lcd.print(" Циклов:  ");
            lcd.setCursor(8, 3); 
            lcd.print(" Съём R:");
            snprintf(LCD_Row_4, 5, "%1d.%02d", Ap/100, Ap%100);
            lcd.print(LCD_Row_4);

      switch(Sub_Mode_aFeed)
      {
        case Sub_Mode_aFeed_Int:
             lcd.setCursor(0, 0);      
             lcd.print(" Внутр  ");
             lcd.setCursor(18, 2);
             snprintf(LCD_Row_3, 3, "%2d", Pass_Total-Pass_Nr+1);
             lcd.print(LCD_Row_3);            
             break;
        case Sub_Mode_aFeed_Man:
             lcd.setCursor(0, 0);      
             lcd.print(" Ручной ");
             lcd.setCursor(18, 2);
             snprintf(LCD_Row_3, 3, "%2d", Pass_Total);
             lcd.print(LCD_Row_3);           
             break;
        case Sub_Mode_aFeed_Ext:
             lcd.setCursor(0, 0);      
             lcd.print(" Наружн ");
             lcd.setCursor(18, 2);
             snprintf(LCD_Row_3, 3, "%2d", Pass_Total-Pass_Nr+1);
             lcd.print(LCD_Row_3);               
             break;
            }                               
    }
        else if (SelectMenu == 2)
            {
             lcd.setCursor(0, 0);
             lcd.print("Текущий  угол:");
             snprintf(LCD_Row_2, 7, "%3ld.%01ld", Spindle_Angle/1000, Spindle_Angle%1000/100);
             lcd.print(LCD_Row_2);
             lcd.print("\5");                           
             lcd.setCursor(0, 1);
             lcd.print("Делим круг на:");
             snprintf(LCD_Row_1, 5,"%3d " , Total_Tooth);
             lcd.print(LCD_Row_1);
             lcd.print("\3\4");                           
             lcd.setCursor(0, 2);
             lcd.print("Выбор отметки:");
             snprintf(LCD_Row_3, 5, "%3d ", Current_Tooth);
             lcd.print(LCD_Row_3);
             lcd.print("\1\2");
             lcd.setCursor(0, 3);
             lcd.print("Угол  сектора:");
             snprintf(LCD_Row_4, 7, "%3ld.%01ld", Required_Angle/1000, Required_Angle%1000/100);
             lcd.print(LCD_Row_4);
             lcd.print("\5");
            }   
   }
   
//================================    КОНУС ЛЕВЫЙ <    ===========================================================================================================================================

   else if (Mode == Mode_Cone_L)
   {
          if (SelectMenu == 1)
           {
            lcd.setCursor(7, 0);
            if (presetUgol == 0)
            {
             snprintf(LCD_Row_1, sizeof(LCD_Row_1), "   %-4.4s ", Cone_Info[Cone_Step].Cone_Print);
             lcd.print(LCD_Row_1);
            }
            else 
             {
             int whole = (int)(tUgol_Z / 10000);      // целая часть градусов
             int frac  = (int)(tUgol_Z % 10000);     // дробная чать градусов (десятитысячные)
             snprintf(LCD_Row_1, 9, "%02d.%04d\5", whole, frac);
             lcd.print(LCD_Row_1);
             }
            lcd.setCursor(15, 0);
            lcd.print("Kонус");                                  
            lcd.setCursor(8, 1);      
            lcd.print(" Подача:");
            snprintf(LCD_Row_2, 5, "%1d.%02d", Feed_mm/100, Feed_mm%100);
            lcd.print(LCD_Row_2);
            lcd.setCursor(8, 2);
            lcd.print(" Циклов:  ");
            lcd.setCursor(8, 3); 
            lcd.print(" Съём \6:");
            snprintf(LCD_Row_4, 5, "%1d.%02d", Ap/100, Ap%100);
            lcd.print(LCD_Row_4); 
      
      switch(Sub_Mode_Cone)
      {
        case Sub_Mode_Cone_Int:
             lcd.setCursor(0, 0);      
             lcd.print("Внутр <");
             lcd.setCursor(18, 2);
             snprintf(LCD_Row_3, 3, "%2d", Pass_Total-Pass_Nr+1);
             lcd.print(LCD_Row_3);         
             break;
        case Sub_Mode_Cone_Man:
             lcd.setCursor(0, 0);      
             lcd.print("Ручной<");
             lcd.setCursor(18, 2);
             snprintf(LCD_Row_3, 3, "%2d", Pass_Total);
             lcd.print(LCD_Row_3);           
             break;
        case Sub_Mode_Cone_Ext:
             lcd.setCursor(0, 0);      
             lcd.print("Наружн<");
             lcd.setCursor(18, 2);
             snprintf(LCD_Row_3, 3, "%2d", Pass_Total-Pass_Nr+1);
             lcd.print(LCD_Row_3);          
             break;
            }                    
           }
           else if (SelectMenu == 2)
           {
            lcd.setCursor(0, 0);
            lcd.print("Конус < ");
            lcd.setCursor(8, 0);
            if (presetUgol == 0)
            {
             snprintf(LCD_Row_1, sizeof(LCD_Row_1), "   %-4.4s ", Cone_Info[Cone_Step].Cone_Print);
             lcd.print(LCD_Row_1);
            }
            else  if (presetUgol == 1 || presetUgol == 2)
             {
             int whole = (int)(tUgol_Z / 10000);      // целая часть градусов
             int frac  = (int)(tUgol_Z % 10000);     // дробная часть градусов (десятитысячные)
             snprintf(LCD_Row_1, 9, "%02d.%04d\5", whole, frac);
             lcd.print(LCD_Row_1);
             }
             lcd.setCursor(16, 0);
            lcd.print("  \1\2");  
            lcd.setCursor(0, 2);
            lcd.print("Коническая        \3 ");
            if (ConL_Thr_flag == true){
            lcd.setCursor(0, 1);
            lcd.print("  В режиме резьба   ");  
            lcd.setCursor(0, 3);
            lcd.print("резьба:    Вкл    \4 ");}
            else
            {             
             if ((Sub_Mode_Cone == Sub_Mode_Cone_Int) || ( Sub_Mode_Cone == Sub_Mode_Cone_Ext))
              {
               long DlinaC = 0; // длина конуса по Z за все проходы 
               if (presetUgol == 0)
                {
                 Cs_Divisor = Cone_Info[Cone_Step].Cs_Div; Cm_Divisor = Cone_Info[Cone_Step].Cm_Div;
                 long long temp = (long long)Ap * Cs_Divisor + ((long long)Ap * Cm_Divisor + 5000LL) / 10000LL;
                 DlinaC = (long)((temp * Pass_Total + 1LL) / 2LL); // ИЗМЕНЕНО: убрано "long DlinaC =" — теперь присваиваем внешней переменной
                }
               else if (presetUgol == 1)
                {
                 Cs_Divisor = V_Cs_Div; Cm_Divisor = V_Cm_Div;
                 long long temp = (long long)Ap * Cs_Divisor + ((long long)Ap * Cm_Divisor + 5000LL) / 10000LL;
                 DlinaC = (long)((temp * Pass_Total + 1LL) / 2LL); // ИЗМЕНЕНО: убрано "long DlinaC ="
                }
               else if (presetUgol == 2)
                {
                 Cs_Divisor = F_V_Cs_Div; Cm_Divisor = F_V_Cm_Div;
                 unsigned long long Ratio_Denom = (unsigned long long)Cs_Divisor * 10000ULL + (unsigned long long)Cm_Divisor;
                 DlinaC = (long)(((long long)Ap * 20000LL * (long long)Pass_Total + (long long)(Ratio_Denom / 2ULL)) / (long long)Ratio_Denom); // ИЗМЕНЕНО: убрано "long DlinaC ="
                }
               lcd.setCursor(0, 1);  
               lcd.print("    Дл.вн.кон.");     
               snprintf(LCD_Row_8, 5, "%3d.", DlinaC/100);
               lcd.print(LCD_Row_8);
               snprintf(LCD_Row_9, 3, "%02d",  DlinaC%100);
               lcd.print(LCD_Row_9);
              }
             else 
              {
               lcd.setCursor(0, 1);
               lcd.print("                    ");
              }    
            lcd.setCursor(0, 3);
            lcd.print("резьба:    Выкл   \4 ");}
           } 
      }
   
//================================    КОНУС ПРАВЫЙ >   ===========================================================================================================================================

   else if (Mode == Mode_Cone_R)
   {
          if (SelectMenu == 1 && Sub_Mode_Cone != Sub_Mode_Cone_Int)
           {
            lcd.setCursor(7, 0);
            if (presetUgol == 0)
            {
             snprintf(LCD_Row_1, sizeof(LCD_Row_1), "   %-4.4s ", Cone_Info[Cone_Step].Cone_Print);
             lcd.print(LCD_Row_1);
            }
            else 
             {
             int whole = (int)(tUgol_Z / 10000);      // целая часть градусов
             int frac  = (int)(tUgol_Z % 10000);     // дробная чать градусов (десятитысячные)
             snprintf(LCD_Row_1, 9, "%02d.%04d\5", whole, frac);
             lcd.print(LCD_Row_1);
             }
            lcd.setCursor(15, 0);
            lcd.print("Kонус");                                  
            lcd.setCursor(8, 1);      
            lcd.print(" Подача:");
            snprintf(LCD_Row_2, 5, "%1d.%02d", Feed_mm/100, Feed_mm%100);
            lcd.print(LCD_Row_2);
            lcd.setCursor(8, 2);
            lcd.print(" Циклов:  ");
            lcd.setCursor(8, 3); 
            lcd.print(" Съём \6:");
            snprintf(LCD_Row_4, 5, "%1d.%02d", Ap/100, Ap%100);
            lcd.print(LCD_Row_4);  
            
      switch(Sub_Mode_Cone)
      {
        case Sub_Mode_Cone_Man:
             lcd.setCursor(0, 0);      
             lcd.print("Ручной>");
             lcd.setCursor(18, 2);
             snprintf(LCD_Row_3, 3, "%2d", Pass_Total);
             lcd.print(LCD_Row_3);            
             break;
        case Sub_Mode_Cone_Ext:
             lcd.setCursor(0, 0);      
             lcd.print("Наружн>");
             lcd.setCursor(18, 2);
             snprintf(LCD_Row_3, 3, "%2d", Pass_Total-Pass_Nr+1);
             lcd.print(LCD_Row_3);        
             break;
            }               
           }
           else if (SelectMenu == 1 && Sub_Mode_Cone == Sub_Mode_Cone_Int)
           {
            lcd.setCursor(0, 0);
             lcd.print("                    ");
             lcd.setCursor(0, 1);     
             lcd.print(" Режим невозможен!  ");
             lcd.setCursor(0, 2);
             lcd.print("                    ");
             lcd.setCursor(0, 3);
             lcd.print("                    ");    
           }
           else if (SelectMenu == 2)
           {
            lcd.setCursor(0, 0);
            lcd.print("Конус > ");
            lcd.setCursor(8, 0);
            if (presetUgol == 0)
            {
             snprintf(LCD_Row_1, sizeof(LCD_Row_1), "   %-4.4s ", Cone_Info[Cone_Step].Cone_Print);
             lcd.print(LCD_Row_1);
            }
            else  if (presetUgol == 1 || presetUgol == 2)
             {
             int whole = (int)(tUgol_Z / 10000);      // целая часть градусов
             int frac  = (int)(tUgol_Z % 10000);     // дробная часть градусов (десятитысячные)
             snprintf(LCD_Row_1, 9, "%02d.%04d\5", whole, frac);
             lcd.print(LCD_Row_1);
             }
             lcd.setCursor(16, 0);
            lcd.print("  \1\2");  
            lcd.setCursor(0, 2);
            lcd.print("Коническая        \3 ");
            if (ConR_Thr_flag == true){
            lcd.setCursor(0, 1);
            lcd.print("  В режиме резьба   "); 
            lcd.setCursor(0, 3);
            lcd.print("резьба:    Вкл    \4 ");}
            else
            {             
             if ((Sub_Mode_Cone == Sub_Mode_Cone_Int) || ( Sub_Mode_Cone == Sub_Mode_Cone_Ext))
              {
               if (presetUgol == 0)  {Cs_Divisor = Cone_Info[Cone_Step].Cs_Div; Cm_Divisor = Cone_Info[Cone_Step].Cm_Div;}
               else  {Cs_Divisor = V_Cs_Div; Cm_Divisor = V_Cm_Div;}
               long long temp = (long long)Ap * Cs_Divisor + ((long long)Ap * Cm_Divisor + 5000LL) / 10000LL;
               long DlinaC = (long)((temp * Pass_Total + 1LL) / 2LL);  // +1 для округления   
               lcd.setCursor(0, 1);  
               lcd.print("    Дл.вн.кон.");     
               snprintf(LCD_Row_8, 5, "%3d.", DlinaC/100);
               lcd.print(LCD_Row_8);
               snprintf(LCD_Row_9, 3, "%02d",  DlinaC%100);
               lcd.print(LCD_Row_9);
              }
             else 
              {
               lcd.setCursor(0, 1);
               lcd.print("                    ");
              }    
            lcd.setCursor(0, 3);
            lcd.print("резьба:    Выкл   \4 ");}
            

           }  
         }
   
//================================    РЕЖИМ ШАРА (Шароточка)   ===========================================================================================================================================

   else if (Mode == Mode_Sphere)
   { 
         
     if (SelectMenu == 1 && Sub_Mode_Sphere != Sub_Mode_Sphere_Int)
      {
        if (Raz == 1) // режим шара
        {  
         lcd.setCursor(0, 0);
         lcd.print("ШAP \6");
         snprintf(LCD_Row_1, 5, "%2ld.%01ld", Sph_R_mm * 2 / 100, Sph_R_mm * 2 / 10 %10);
         lcd.print(LCD_Row_1);
         lcd.print("мм");
         lcd.setCursor(8, 1);      
         lcd.print(" Подача:");
         snprintf(LCD_Row_2, 5, "%1d.%02d", Feed_mm/100, Feed_mm%100);
         lcd.print(LCD_Row_2);
         
          if (Sub_Mode_Sphere == Sub_Mode_Sphere_Man)
          {  
             lcd.setCursor(11, 0);
             lcd.print(" Oтключен");
          }
          else if (Sub_Mode_Sphere == Sub_Mode_Sphere_Ext)
          {  
             lcd.setCursor(11, 0);
             lcd.print("  Включен");
          }
          lcd.setCursor(8, 2);
          lcd.print(" Ножка:\6"); 
          snprintf(LCD_Row_3, 5, "%ld.%02ld", Bar_R_mm*2/100, Bar_R_mm*2%100);
          lcd.print(LCD_Row_3);
          lcd.setCursor(8, 3);
          lcd.print(" Заходов:");
          snprintf(LCD_Row_4, 4, "%3ld", Pass_Total_Sphr+2-Pass_Nr); 
          lcd.print(LCD_Row_4); 
        }  
        //////////////////////////////// РЕЖИМ ОТРЕЗАНИЯ С РАЗБЕЖКОЙ //////////////////////////////////////
        else if (Raz == 2)
         {  
         lcd.setCursor(0, 0);
         lcd.print("ОТРЕЗАНИЕ");
         lcd.setCursor(9, 0);
         snprintf(LCD_Row_1, 5, "%3ld", Raz_R);
         lcd.print(LCD_Row_1);
         lcd.setCursor(8, 1);      
         lcd.print(" Подача:");
         snprintf(LCD_Row_2, 5, "%1d.%02d", Feed_mm/100, Feed_mm%100);
         lcd.print(LCD_Row_2);
         
          if (Sub_Mode_Sphere == Sub_Mode_Sphere_Man)
          {  
             lcd.setCursor(12, 0);
             lcd.print(" мм\6 Руч");
          }
          else if (Sub_Mode_Sphere == Sub_Mode_Sphere_Ext)
          {  
             lcd.setCursor(12, 0);
             lcd.print( " мм\6 Авт");
          }
          lcd.setCursor(8, 2);
          lcd.print(" Шаг  \6:"); 
          snprintf(LCD_Row_3, 5, "%1d.%02d", Ap/100, Ap%100);
          lcd.print(LCD_Row_3);
          lcd.setCursor(8, 3);
          lcd.print(" Смещен:");
          snprintf(LCD_Row_4, 5, "%1d.%02d", Staggered_Width/100, Staggered_Width%100); 
          lcd.print(LCD_Row_4); 
        }   
        /////////////////////////////////////////////////////////////////////////////////////////////////////
        //////////////////////////////////////////////////////////////////////////////////////////////////////
      }
      else if (SelectMenu == 2)
      {  
         lcd.setCursor(0, 0);
         lcd.print("Шиpина peзцa: ");
         snprintf(LCD_Row_1, 5, "%1d.%02d", Cutter_Width/100, Cutter_Width%100);
         lcd.print(LCD_Row_1);
         lcd.print("мм");
         lcd.setCursor(0, 1);
         lcd.print("Шaг по ocи Z: ");
         snprintf(LCD_Row_2, 5, "%1d.%02d", Cutting_Width/100, Cutting_Width%100);
         lcd.print(LCD_Row_2);
         lcd.print("мм"); 
         lcd.setCursor(0, 2);
         lcd.print("                    ");
         lcd.setCursor(0, 3);
         lcd.print("                    ");
      } 
       if (Sub_Mode_Sphere == Sub_Mode_Sphere_Int)
         {
             lcd.setCursor(0, 0);
             lcd.print("                    ");
             lcd.setCursor(0, 1);     
             lcd.print(" Режим невозможен!  ");
             lcd.setCursor(0, 2);
             lcd.print("                    ");
             lcd.setCursor(0, 3);
             lcd.print("                    "); 
         }            
   }
//================================    Делилка  ===========================================================================================================================================
   else if (Mode == Mode_Divider)
{
                       

                           lcd.setCursor(0, 0);
                           lcd.print("    Текущий угол    ");
                           lcd.setCursor(0, 1);
                           lcd.print("       ");
                           snprintf(LCD_Row_2, 9, "%3ld.%01ld", Spindle_Angle/1000, Spindle_Angle%1000/100);
                           lcd.print(LCD_Row_2);
                           lcd.print("\5       "); 
                           lcd.setCursor(0, 2);   
                           lcd.print("                    "); 
                           lcd.setCursor(0, 3);
                           lcd.print("Сброс кнопкой Селект");                        
                  
                         
                          } 


//================================    Зарезервированный режим  ===========================================================================================================================================
   
   else if (Mode == Mode_Reserve)  
   {
           
          lcd.setCursor(0, 0);
          //lcd.print("                    ");
          lcd.print("   Для управления   ");
          lcd.setCursor(0, 1);
          //lcd.print("       РЕЗЕРВ       "); 
          lcd.print("станком с помощью ИИ"); 
          lcd.setCursor(0, 2);
          //lcd.print("                    ");
          lcd.print("   введите пароль   ");
          lcd.setCursor(0, 3);
          lcd.print("       ______       ");
          //lcd.print(" Hand_Count ");
          //snprintf(LCD_Row_1, sizeof(LCD_Row_1), "%8ld", Hand_Count);
          //lcd.print(LCD_Row_1);
         
   }
      
 
}
