Python-скрипты для работы с R4875 через CAN-мост (прошивка стенда, NTS по UART).
Python 3.12 + pyserial. Запускать из этой папки: cd tools; python <скрипт>.
Порт: в nts_test/bridge/psu/bridge_selftest/step1 по умолчанию COM4 (или аргумент),
в offline1/offline_set/tel_after - переменная окружения PSU_PORT (по умолчанию COM7).
CH340 при переподключении меняет номер порта - проверять:
  python -c "import serial.tools.list_ports as l; [print(p.device) for p in l.comports()]"

Библиотека:
  nts_test.py   класс Nts: кадр [addr][cmd][data][CRC16 Modbus LE], адрес 1, 115200.
  bridge.py     класс Bridge(Nts): can_tx (cm10), can_log (cm11), can_status (cm12),
                can_ctrl (cm13: 0 restart, 1 normal, 2 monitor, 3 clear, 4 loopback).
  psu.py        класс Psu(Bridge): telemetry() - запрос 108040FE и разбор 0x70..0x83,
                write_reg(reg, value) - запись 108180FE, uint32 BE.

Скрипты:
  bridge_selftest.py  самопроверка моста и NTS в loopback (блок не нужен).
  step1.py            пример: лимит тока online (0x03) и напряжение online (0x00).
  offline_set.py      запись регистров и телеметрия:
                        python offline_set.py 01=56.0 04=68 n=3
                      значение с точкой умножается на 1024, без точки пишется как есть.
                      Ток: raw = I_A * 13.65. Online: 00 U, 03 I. Offline (EEPROM): 01 U, 04 I.
  tel_after.py        python tel_after.py <пауза_с> <N>: молчать паузу, затем N запросов
                      телеметрии (проверка перехода в offline после ~75 с тишины).
  offline1.py         полный тест offline-уставок: запись 01/04, тишина, проверка.
  ex3.py              извлечение текста из PDF (zlib + TJ), для руководства на блок.

ВНИМАНИЕ: регистры 01/04 пишутся в EEPROM блока (ограниченный ресурс), не писать в цикле.
Подробности протокола и результаты проверок - ../R4875_DOC.TXT, раздел 7.
