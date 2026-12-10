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
      lcd.print("      WARNING      "); // RU: ВНИМАНИЕ | BG: Внимание
      lcd.setCursor(0, 1);
      lcd.print("Set Joystick "); // RU: Установите джойстик | BG: Поставете джойстика
      lcd.setCursor(0, 2);
      lcd.print("   to Neutral    ");  // RU: в нейтральное | BG: в неутрално положение
      lcd.setCursor(0, 3);
      lcd.print("     Position      "); // RU: положение | BG: Положение
      return;   
   } 
  
   if      (err_1_flag == true)
   {
      lcd.setCursor(0, 0);
      lcd.print(" WARNING          "); // RU: ВНИМАНИЕ | BG: Внимание
      lcd.setCursor(0, 1);
      lcd.print("                    ");
      lcd.setCursor(0, 2);
      lcd.print("   SET THE LIMIT<-|->!");  // RU: УСТАНОВИТЕ УПОРЫ! | BG: Поставете ограничителите!
      lcd.setCursor(0, 3);
      lcd.print("                    ");
      return;   
   }
   else if (err_2_flag == true)
   {
      lcd.setCursor(0, 0);
      lcd.print(" WARNING          "); // RU: ВНИМАНИЕ | BG: Внимание
      lcd.setCursor(0, 1);     
      lcd.print("                    ");
      lcd.setCursor(0, 2);
      lcd.print("MOVE SUPORT  "); // RU: УСТАНОВИТЕ СУППОРТ | BG: Преместете супорта
      lcd.setCursor(0, 3);
      lcd.print(" TO HOME POSITION!");       // RU: В ИСХОДНУЮ ПОЗИЦИЮ! | BG: в изходно положение!
      return;   
   }
   else if (Complete_flag == true)
   {
      lcd.setCursor(0, 0);
      lcd.print("                    ");
      lcd.setCursor(0, 1);     
      lcd.print("OPERATION COMPLETE! "); // RU: ОПЕРАЦИЯ ЗАВЕРШЕНА! | BG: Операцията е завършена!
      lcd.setCursor(0, 2);
      lcd.print("                    ");
      lcd.setCursor(0, 3);
      lcd.print("                    ");       
      return;   
   }  
   else if (isPausedAfterStep == true)
   {
      lcd.setCursor(0, 0);
      lcd.print("       PAUSE        "); // RU: ПАУЗА | BG: Пауза
      lcd.setCursor(0, 1);     
      lcd.print("  to Continue   "); // RU: для продолжения | BG: за да продължите
      lcd.setCursor(0, 2);
      lcd.print("  Press the Upper   "); // RU: нажмите верхнюю | BG: натиснете горния
      lcd.setCursor(0, 3);
      lcd.print("   Menu Button \3    ");        // RU: кнопку меню | BG: бутон на менюто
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
         lcd.print("   Enter Diameter    "); // RU: Ввод диаметра | BG: Въвеждане на диаметър
         lcd.setCursor(0, 1);
         lcd.print("    Detail       "); // RU: заготовки | BG: Заготовка
         lcd.setCursor(0, 2);
         lcd.print("\3\4                  ");
         lcd.setCursor(0, 3);
         if (MSize_X_mm <= 0)
         lcd.print(" Diameter    "); // RU: Диаметр | BG: Диаметър
         else 
         lcd.print(" Diameter   -");  // RU: Диаметр | BG: Диаметър
         snprintf(LCD_Row_7, 7, "%3ld.%02d", abs(MSize_X_mm/100), abs(MSize_X_mm%100));
         lcd.print(LCD_Row_7);
         lcd.print("mm");   // RU: мм | BG: мм
     }
     ////////////////////////дистанционные лимиты/////////////////////////////////
     if ((Mode == Mode_Feed      && SelectMenu == 4) || 
         (Mode == Mode_Cone_L    && SelectMenu == 4) ||
         (Mode == Mode_Cone_R    && SelectMenu == 4) || 
         (Mode == Mode_aFeed     && SelectMenu == 4) || 
         (Mode == Mode_Thread    && SelectMenu == 4))
        {
         lcd.setCursor(0, 0);
          lcd.print("REMOTE LIMITS"); // RU: ДИСТАНЦИОННЫЕ ЛИМИТЫ | BG: Дистанционни ограничители
          lcd.setCursor(0, 1);
          lcd.print("                    ");
          lcd.setCursor(0, 2); 
          lcd.print("Distance          ");  // RU: Расстояние | BG: Разстояние
          lcd.setCursor(0, 3);
          lcd.print("to Limit: "); // RU: до лимита: | BG: до ограничителя:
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
         lcd.print(" random ANGLE "); //для отладки // RU: ПРОИЗВОЛЬНЫЙ УГОЛ | BG: Произволен ъгъл
         lcd.setCursor(19, 0); //для отладки
         lcd.print (presetUgol); //для отладки
         lcd.setCursor(0, 1);
         //lcd.print("                    ");
         lcd.print(" Relative to Z Axis "); // RU: относительно оси Z | BG: спрямо оста Z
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
         if ((presetUgol == 1 && V_Cs_Div > 0) || (presetUgol == 2 && F_V_Cs_Div > 0))         lcd.print("    ON    "); // RU: ВКЛ | BG: Включено
         else if (presetUgol == 0)   lcd.print("    OFF   "); // RU: ВЫКЛ | BG: Изключено
         else if ((presetUgol == 1 && V_Cs_Div == 0) || (presetUgol == 2 && F_V_Cs_Div == 0))      lcd.print(" Not Possible"); // RU: Невозможен | BG: Недостъпно / невъзможно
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
      if (Sub_Mode_Thread == Sub_Mode_Thread_Man) lcd.print("Manual"); // RU: Ручн | BG: Ръчен режим
      else if (Sub_Mode_Thread == Sub_Mode_Thread_Int) lcd.print("Internal"); // RU: Внутр | BG: Вътрешна обработка / резба
      else if (Sub_Mode_Thread ==  Sub_Mode_Thread_Ext) lcd.print("External"); // RU: Внеш | BG: Външна обработка / резба

      if ((Ph > 1) && (ConL_Thr_flag == false || ConR_Thr_flag == false)) //для многозаходной резьбы
       {
        lcd.setCursor(5, 0);
        lcd.print("       Thread ");   // RU: Резьба | BG: Резба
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
        lcd.print("Thread"); // RU: Резьба | BG: Резба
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
        lcd.print("Thread"); // RU: Резьба | BG: Резба
       }
      else //обычная однозаходная НЕконусная резьба
       {
        lcd.setCursor(5, 0);
        lcd.print("       Thread  "); // RU: Резьба | BG: Резба
       }

      lcd.setCursor(8, 1);
      lcd.print(" Pitch: "); // RU: Шаг | BG: Стъпка 
      lcd.setCursor(14, 1);       
      snprintf(LCD_Row_2, 7, "%s", Thread_Info[Thread_Step].Thread_Print);  
      lcd.print(LCD_Row_2);

      lcd.setCursor(8, 2);
      lcd.print(" Cycles:  "); // RU: Циклов: | BG: Цикли:
      lcd.setCursor(18, 2);
      snprintf(LCD_Row_3, 3, "%2d", (Thread_Info[Thread_Step].Pass - Pass_Nr+1 + PASS_FINISH + Pass_Fin) + Thr_Pass_Summ );
      lcd.print(LCD_Row_3);
                      
      if (Ph >1) //для многозаходной
       {
        int Thstep_mm = Thread_Info[Thread_Step].Step * 100 * Ph;  
        lcd.setCursor(8, 3); 
        lcd.print(" Lead: ");  // RU: Ход: | BG: Ход на резбата
        snprintf(LCD_Row_8, 5, "%1d.%02d", Thstep_mm/100, Thstep_mm%100);
        lcd.print(LCD_Row_8);
        lcd.print("mm");   // RU: мм | BG: мм
       }
      else //для однозаходной
       { 
        lcd.setCursor(8, 3);
        lcd.print(" RPM: ");  // RU: Об/мин: | BG: Обороти в минута
        snprintf(LCD_Row_9, 4, "%3d", Thread_Info[Thread_Step].Limit_Print); 
        lcd.print(LCD_Row_9);
       }
      }
      
         else if (SelectMenu == 2) 
         {
             int Thstep_mm = Thread_Info[Thread_Step].Step * 100 * Ph;  
             lcd.setCursor(0, 0);                            
             lcd.print("Finish Passes: \1\2 ");  // RU: Чист проходов: | BG: Чистови проходи:
             snprintf(LCD_Row_3, 3, "%2d", PASS_FINISH + Pass_Fin);
             lcd.print(LCD_Row_3);
             lcd.setCursor(0, 1);
             lcd.print("MultiStartThread  : \3\4 "); // RU: Колич заходов: | BG: Брой заходи на резбата
             snprintf(LCD_Row_4, 3, "%2d", Ph);
             lcd.print(LCD_Row_4);
             lcd.setCursor(0, 2); 
             lcd.print("Thread Lead:  "); // RU: Ход резьбы: | BG: Ход на резбата
             snprintf(LCD_Row_5, 5, "%1d.%02d", Thstep_mm/100, Thstep_mm%100);
             lcd.print(LCD_Row_5);
             lcd.print("mm");  // RU: мм | BG: мм
             lcd.setCursor(0, 3);
             lcd.print("Thread Step:   ");         // RU: Шаг резьбы: | BG: Стъпка на резбата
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
            lcd.print("\2  Synchronous *");} // RU: Синхрон | BG: Синхронно
            else{
            lcd.setCursor(8, 0);
            lcd.print("\2  Synchronous  ");           // RU: Синхрон | BG: Синхронно
            }
            lcd.setCursor(8, 1);      
            lcd.print(" Feed:"); // RU: Подача: | BG: Подаване:
            snprintf(LCD_Row_2, 5, "%1d.%02d", Feed_mm/100, Feed_mm%100);
            lcd.print(LCD_Row_2);
            lcd.setCursor(8, 2);
            lcd.print(" Cycles:  "); // RU: Циклов: | BG: Цикли:
            lcd.setCursor(8, 3); 
            lcd.print(" Cut Depth \6:"); // RU: Съём: | BG: Дълбочина на снемане
            snprintf(LCD_Row_4, 5, "%1d.%02d", Ap/100, Ap%100);
            lcd.print(LCD_Row_4); 
                  
      switch(Sub_Mode_Feed)
      {
        case Sub_Mode_Feed_Int:
             lcd.setCursor(0, 0);      
             lcd.print(" Internal  "); // RU: Внутр | BG: Вътрешна обработка / резба
             lcd.setCursor(18, 2);
             snprintf(LCD_Row_3, 3, "%2d", Pass_Total-Pass_Nr+1);
             lcd.print(LCD_Row_3);     
             break;
        case Sub_Mode_Feed_Man:             
             lcd.setCursor(0, 0);      
             lcd.print(" Manual "); // RU: Ручной | BG: Ръчен режим
             lcd.setCursor(18, 2);
             snprintf(LCD_Row_3, 3, "%2d", Pass_Total);
             lcd.print(LCD_Row_3);            
             break;
        case Sub_Mode_Feed_Ext:
             lcd.setCursor(0, 0);      
             lcd.print(" External "); // RU: Наружный | BG: Външен режим
             lcd.setCursor(18, 2);
             snprintf(LCD_Row_3, 3, "%2d", Pass_Total-Pass_Nr+1);
             lcd.print(LCD_Row_3);           
             break;
            }                    
         }
              else if (SelectMenu == 2){
              lcd.setCursor(0, 0);
              lcd.print("Z Rebound: \1\2"); // RU: Отскок Z: | BG: Отдръпване по Z
              snprintf(LCD_Row_8, 16, " %2ld.%02dmm", abs(OTSKOK_Z_mm/100), abs(OTSKOK_Z_mm%100));
              lcd.print(LCD_Row_8);  
              lcd.setCursor(0, 1);
              lcd.print("                    ");
              lcd.setCursor(0, 2);
              lcd.print("Release \3        "); // RU: Ослабление | BG: Отпускане
              lcd.setCursor(0, 3);
              lcd.print("Z Tension:  \4");  // RU: натяга Z: | BG: Натягане по Z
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
            lcd.print("\2  Asynchronous "); // RU: Асинхрон | BG: Асинхронно
            lcd.setCursor(8, 1);      
            lcd.print(" Feed: "); // RU: Подача | BG: Подаване
            snprintf(LCD_Row_2, 4, "%3d", aFeed_mm);
            lcd.print(LCD_Row_2);
            lcd.setCursor(8, 2);
            lcd.print(" Cycles:  "); // RU: Циклов: | BG: Цикли:
            lcd.setCursor(8, 3); 
            lcd.print(" R Cut Depth:"); // RU: Съём R: | BG: Дълбочина на снемане R
            snprintf(LCD_Row_4, 5, "%1d.%02d", Ap/100, Ap%100);
            lcd.print(LCD_Row_4);

      switch(Sub_Mode_aFeed)
      {
        case Sub_Mode_aFeed_Int:
             lcd.setCursor(0, 0);      
             lcd.print(" Internal  "); // RU: Внутр | BG: Вътрешна обработка / резба
             lcd.setCursor(18, 2);
             snprintf(LCD_Row_3, 3, "%2d", Pass_Total-Pass_Nr+1);
             lcd.print(LCD_Row_3);            
             break;
        case Sub_Mode_aFeed_Man:
             lcd.setCursor(0, 0);      
             lcd.print(" Manual "); // RU: Ручной | BG: Ръчен режим
             lcd.setCursor(18, 2);
             snprintf(LCD_Row_3, 3, "%2d", Pass_Total);
             lcd.print(LCD_Row_3);           
             break;
        case Sub_Mode_aFeed_Ext:
             lcd.setCursor(0, 0);      
             lcd.print(" External "); // RU: Наружный | BG: Външен режим
             lcd.setCursor(18, 2);
             snprintf(LCD_Row_3, 3, "%2d", Pass_Total-Pass_Nr+1);
             lcd.print(LCD_Row_3);               
             break;
            }                               
    }
        else if (SelectMenu == 2)
            {
             lcd.setCursor(0, 0);
             lcd.print("Current Angle:"); // RU: Текущий угол: | BG: Текущ ъгъл:
             snprintf(LCD_Row_2, 7, "%3ld.%01ld", Spindle_Angle/1000, Spindle_Angle%1000/100);
             lcd.print(LCD_Row_2);
             lcd.print("\5");                           
             lcd.setCursor(0, 1);
             lcd.print("Divide Circle By:"); // RU: Делим круг на: | BG: Разделяне на окръжността на:
             snprintf(LCD_Row_1, 5,"%3d " , Total_Tooth);
             lcd.print(LCD_Row_1);
             lcd.print("\3\4");                           
             lcd.setCursor(0, 2);
             lcd.print("Select Index:"); // RU: Выбор отметки: | BG: Избор на деление:
             snprintf(LCD_Row_3, 5, "%3d ", Current_Tooth);
             lcd.print(LCD_Row_3);
             lcd.print("\1\2");
             lcd.setCursor(0, 3);
             lcd.print("Sector Angle:"); // RU: Угол сектора: | BG: Ъгъл на сектора:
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
            lcd.print("Cone"); // RU: Конус | BG: Конус                                   // RU: Конус | BG: Конус
            lcd.setCursor(8, 1);      
            lcd.print(" Feed:"); // RU: Подача: | BG: Подаване:
            snprintf(LCD_Row_2, 5, "%1d.%02d", Feed_mm/100, Feed_mm%100);
            lcd.print(LCD_Row_2);
            lcd.setCursor(8, 2);
            lcd.print(" Cycles:  "); // RU: Циклов: | BG: Цикли:
            lcd.setCursor(8, 3); 
            lcd.print(" Cut Depth \6:"); // RU: Съём: | BG: Дълбочина на снемане
            snprintf(LCD_Row_4, 5, "%1d.%02d", Ap/100, Ap%100);
            lcd.print(LCD_Row_4); 
      
      switch(Sub_Mode_Cone)
      {
        case Sub_Mode_Cone_Int:
             lcd.setCursor(0, 0);      
             lcd.print("Internal <"); // RU: Внутр < | BG: Вътрешен конус наляво
             lcd.setCursor(18, 2);
             snprintf(LCD_Row_3, 3, "%2d", Pass_Total-Pass_Nr+1);
             lcd.print(LCD_Row_3);         
             break;
        case Sub_Mode_Cone_Man:
             lcd.setCursor(0, 0);      
             lcd.print("Manual <"); // RU: Ручной< | BG: Ръчен режим наляво
             lcd.setCursor(18, 2);
             snprintf(LCD_Row_3, 3, "%2d", Pass_Total);
             lcd.print(LCD_Row_3);           
             break;
        case Sub_Mode_Cone_Ext:
             lcd.setCursor(0, 0);      
             lcd.print("External <"); // RU: Наружн< | BG: Външен конус наляво
             lcd.setCursor(18, 2);
             snprintf(LCD_Row_3, 3, "%2d", Pass_Total-Pass_Nr+1);
             lcd.print(LCD_Row_3);          
             break;
            }                    
           }
           else if (SelectMenu == 2)
           {
            lcd.setCursor(0, 0);
            lcd.print("Cone < "); // RU: Конус < | BG: Ляв конус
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
            lcd.print("Taper Thread        \3 "); // RU: Коническая | BG: Конична резба
            if (ConL_Thr_flag == true){
            lcd.setCursor(0, 1);
            lcd.print("  Thread Mode   ");   // RU: В режиме резьба | BG: В режим резбонарязване
            lcd.setCursor(0, 3);
            lcd.print("Thread: ON    \4 ");} // RU: резьба: Вкл | BG: Резба: включена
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
               lcd.print("Internal Cone Length"); // RU: Дл.вн.кон. | BG: Дължина на вътрешния конус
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
            lcd.print("Thread: OFF   \4 ");} // RU: резьба: Выкл | BG: Резба: изключена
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
            lcd.print("Cone"); // RU: Конус | BG: Конус                                   // RU: Конус | BG: Конус
            lcd.setCursor(8, 1);      
            lcd.print(" Feed:"); // RU: Подача: | BG: Подаване:
            snprintf(LCD_Row_2, 5, "%1d.%02d", Feed_mm/100, Feed_mm%100);
            lcd.print(LCD_Row_2);
            lcd.setCursor(8, 2);
            lcd.print(" Cycles:  "); // RU: Циклов: | BG: Цикли:
            lcd.setCursor(8, 3); 
            lcd.print(" Cut Depth \6:"); // RU: Съём: | BG: Дълбочина на снемане
            snprintf(LCD_Row_4, 5, "%1d.%02d", Ap/100, Ap%100);
            lcd.print(LCD_Row_4);  
            
      switch(Sub_Mode_Cone)
      {
        case Sub_Mode_Cone_Man:
             lcd.setCursor(0, 0);      
             lcd.print("Manual >"); // RU: Ручной> | BG: Ръчен режим надясно
             lcd.setCursor(18, 2);
             snprintf(LCD_Row_3, 3, "%2d", Pass_Total);
             lcd.print(LCD_Row_3);            
             break;
        case Sub_Mode_Cone_Ext:
             lcd.setCursor(0, 0);      
             lcd.print("External >"); // RU: Наружн> | BG: Външен конус надясно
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
             lcd.print(" Mode NotPossible!  "); // RU: Режим невозможен! | BG: Режимът е невъзможен!
             lcd.setCursor(0, 2);
             lcd.print("                    ");
             lcd.setCursor(0, 3);
             lcd.print("                    ");    
           }
           else if (SelectMenu == 2)
           {
            lcd.setCursor(0, 0);
            lcd.print("Cone > "); // RU: Конус > | BG: Десен конус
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
            lcd.print("Taper Thread        \3 "); // RU: Коническая | BG: Конична резба
            if (ConR_Thr_flag == true){
            lcd.setCursor(0, 1);
            lcd.print("  Thread Mode   ");  // RU: В режиме резьба | BG: В режим резбонарязване
            lcd.setCursor(0, 3);
            lcd.print("Thread: ON    \4 ");} // RU: резьба: Вкл | BG: Резба: включена
            else
            {             
             if ((Sub_Mode_Cone == Sub_Mode_Cone_Int) || ( Sub_Mode_Cone == Sub_Mode_Cone_Ext))
              {
               if (presetUgol == 0)  {Cs_Divisor = Cone_Info[Cone_Step].Cs_Div; Cm_Divisor = Cone_Info[Cone_Step].Cm_Div;}
               else  {Cs_Divisor = V_Cs_Div; Cm_Divisor = V_Cm_Div;}
               long long temp = (long long)Ap * Cs_Divisor + ((long long)Ap * Cm_Divisor + 5000LL) / 10000LL;
               long DlinaC = (long)((temp * Pass_Total + 1LL) / 2LL);  // +1 для округления   
               lcd.setCursor(0, 1);  
               lcd.print("Internal Cone Length"); // RU: Дл.вн.кон. | BG: Дължина на вътрешния конус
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
            lcd.print("Thread: OFF   \4 ");} // RU: резьба: Выкл | BG: Резба: изключена
            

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
         lcd.print("Sphere \6"); // RU: ШАР | BG: Сфера / сферична обработка
         snprintf(LCD_Row_1, 5, "%2ld.%01ld", Sph_R_mm * 2 / 100, Sph_R_mm * 2 / 10 %10);
         lcd.print(LCD_Row_1);
         lcd.print("mm"); // RU: мм | BG: мм
         lcd.setCursor(8, 1);      
         lcd.print(" Feed:"); // RU: Подача: | BG: Подаване:
         snprintf(LCD_Row_2, 5, "%1d.%02d", Feed_mm/100, Feed_mm%100);
         lcd.print(LCD_Row_2);
         
          if (Sub_Mode_Sphere == Sub_Mode_Sphere_Man)
          {  
             lcd.setCursor(11, 0);
             lcd.print(" Disabled"); // RU: Отключен | BG: Изключен
          }
          else if (Sub_Mode_Sphere == Sub_Mode_Sphere_Ext)
          {  
             lcd.setCursor(11, 0);
             lcd.print("  Enabled"); // RU: Включен | BG: Включен
          }
          lcd.setCursor(8, 2);
          lcd.print(" Stem:\6");  // RU: Ножка: | BG: Шийка / краче
          snprintf(LCD_Row_3, 5, "%ld.%02ld", Bar_R_mm*2/100, Bar_R_mm*2%100);
          lcd.print(LCD_Row_3);
          lcd.setCursor(8, 3);
          lcd.print(" Passes:"); // RU: Заходов: | BG: Проходи:
          snprintf(LCD_Row_4, 4, "%3ld", Pass_Total_Sphr+2-Pass_Nr); 
          lcd.print(LCD_Row_4); 
        }  
        //////////////////////////////// РЕЖИМ ОТРЕЗАНИЯ С РАЗБЕЖКОЙ //////////////////////////////////////
        else if (Raz == 2)
         {  
         lcd.setCursor(0, 0);
         lcd.print("PARTING"); // RU: ОТРЕЗАНИЕ | BG: Отрязване
         lcd.setCursor(9, 0);
         snprintf(LCD_Row_1, 5, "%3ld", Raz_R);
         lcd.print(LCD_Row_1);
         lcd.setCursor(8, 1);      
         lcd.print(" Feed:"); // RU: Подача: | BG: Подаване:
         snprintf(LCD_Row_2, 5, "%1d.%02d", Feed_mm/100, Feed_mm%100);
         lcd.print(LCD_Row_2);
         
          if (Sub_Mode_Sphere == Sub_Mode_Sphere_Man)
          {  
             lcd.setCursor(12, 0);
             lcd.print(" mm\6 Manual"); // RU: Руч | BG: Ръчно
          }
          else if (Sub_Mode_Sphere == Sub_Mode_Sphere_Ext)
          {  
             lcd.setCursor(12, 0);
             lcd.print( " mm\6 Auto"); // RU: Авт | BG: Автоматично
          }
          lcd.setCursor(8, 2);
          lcd.print(" Pitch  \6:");  // RU: Шаг: | BG: Стъпка на резбата:
          snprintf(LCD_Row_3, 5, "%1d.%02d", Ap/100, Ap%100);
          lcd.print(LCD_Row_3);
          lcd.setCursor(8, 3);
          lcd.print(" Offset:"); // RU: Смещен: | BG: Отместване:
          snprintf(LCD_Row_4, 5, "%1d.%02d", Staggered_Width/100, Staggered_Width%100); 
          lcd.print(LCD_Row_4); 
        }   
        /////////////////////////////////////////////////////////////////////////////////////////////////////
        //////////////////////////////////////////////////////////////////////////////////////////////////////
      }
      else if (SelectMenu == 2)
      {  
         lcd.setCursor(0, 0);
         lcd.print("CutterWidth: "); // RU: Ширина резца: | BG: Ширина на ножа
         snprintf(LCD_Row_1, 5, "%1d.%02d", Cutter_Width/100, Cutter_Width%100);
         lcd.print(LCD_Row_1);
         lcd.print("mm"); // RU: мм | BG: мм
         lcd.setCursor(0, 1);
         lcd.print("Step Along Z: "); // RU: Шаг по оси Z: | BG: Стъпка по оста Z
         snprintf(LCD_Row_2, 5, "%1d.%02d", Cutting_Width/100, Cutting_Width%100);
         lcd.print(LCD_Row_2);
         lcd.print("mm");  // RU: мм | BG: мм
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
             lcd.print(" Mode NotPossible!  "); // RU: Режим невозможен! | BG: Режимът е невъзможен!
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
                           lcd.print("    Current Angle    "); // RU: Текущий угол | BG: Текущ ъгъл
                           lcd.setCursor(0, 1);
                           lcd.print("       ");
                           snprintf(LCD_Row_2, 9, "%3ld.%01ld", Spindle_Angle/1000, Spindle_Angle%1000/100);
                           lcd.print(LCD_Row_2);
                           lcd.print("\5       "); 
                           lcd.setCursor(0, 2);   
                           lcd.print("                    "); 
                           lcd.setCursor(0, 3);
                           lcd.print("Reset with Select Button");                         // RU: Сброс кнопкой Селект | BG: Нулиране с бутона Select
                  
                         
                          } 


//================================    Зарезервированный режим  ===========================================================================================================================================
   
   else if (Mode == Mode_Reserve)  
   {
           
          lcd.setCursor(0, 0);
          //lcd.print("                    ");
          lcd.print("   To Control   "); // RU: Для управления | BG: За управление
          lcd.setCursor(0, 1);
          //lcd.print("       РЕЗЕРВ       "); 
          lcd.print("the Machine with AI");  // RU: станком с помощью ИИ | BG: на машината чрез ИИ
          lcd.setCursor(0, 2);
          //lcd.print("                    ");
          lcd.print("   Enter Password   "); // RU: введите пароль | BG: въведете парола
          lcd.setCursor(0, 3);
          lcd.print("       ______       ");
          //lcd.print(" Hand_Count ");
          //snprintf(LCD_Row_1, sizeof(LCD_Row_1), "%8ld", Hand_Count);
          //lcd.print(LCD_Row_1);
         
   }
      
 
}
