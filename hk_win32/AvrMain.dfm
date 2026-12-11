object Form1: TForm1
  Left = 668
  Top = 212
  Width = 615
  Height = 531
  Caption = 'AvrSt'
  Color = clBtnFace
  Font.Charset = DEFAULT_CHARSET
  Font.Color = clWindowText
  Font.Height = -11
  Font.Name = 'MS Sans Serif'
  Font.Style = []
  OldCreateOrder = False
  OnCreate = FormCreate
  OnDestroy = FormDestroy
  PixelsPerInch = 96
  TextHeight = 13
  object Label1: TLabel
    Left = 0
    Top = 8
    Width = 19
    Height = 13
    Caption = 'Port'
  end
  object Label2: TLabel
    Left = 304
    Top = 8
    Width = 25
    Height = 13
    Caption = 'Addr:'
  end
  object Label3: TLabel
    Left = 528
    Top = 8
    Width = 20
    Height = 13
    Caption = 'pps:'
  end
  object Label4: TLabel
    Left = 552
    Top = 8
    Width = 24
    Height = 13
    Caption = '0000'
  end
  object ComboBox1: TComboBox
    Left = 24
    Top = 8
    Width = 73
    Height = 21
    Style = csDropDownList
    ItemHeight = 13
    TabOrder = 0
  end
  object Button1: TButton
    Left = 104
    Top = 8
    Width = 41
    Height = 17
    Caption = 'Open'
    TabOrder = 1
    OnClick = Button1Click
  end
  object Button2: TButton
    Left = 152
    Top = 8
    Width = 41
    Height = 17
    Caption = 'Close'
    TabOrder = 2
    OnClick = Button2Click
  end
  object CheckBox1: TCheckBox
    Left = 200
    Top = 8
    Width = 57
    Height = 17
    Caption = 'RxRdy'
    Enabled = False
    TabOrder = 3
  end
  object CheckBox2: TCheckBox
    Left = 256
    Top = 8
    Width = 41
    Height = 17
    Caption = 'Act'
    Enabled = False
    TabOrder = 4
  end
  object Edit1: TEdit
    Left = 328
    Top = 8
    Width = 25
    Height = 21
    TabOrder = 5
    Text = '1'
  end
  object CheckBox3: TCheckBox
    Left = 360
    Top = 8
    Width = 65
    Height = 17
    Caption = 'OnLine'
    TabOrder = 6
    OnClick = CheckBox3Click
  end
  object StatusBar1: TStatusBar
    Left = 0
    Top = 473
    Width = 599
    Height = 19
    Panels = <
      item
        Width = 50
      end>
    SimplePanel = False
  end
  object Button3: TButton
    Left = 456
    Top = 8
    Width = 65
    Height = 17
    Caption = 'Lost'
    TabOrder = 8
    OnClick = Button3Click
  end
  object PageControl1: TPageControl
    Left = 16
    Top = 40
    Width = 561
    Height = 417
    ActivePage = TabSheet1
    TabOrder = 9
    object TabSheet1: TTabSheet
      Caption = 'Minitor/Control'
      object Bevel1: TBevel
        Left = 72
        Top = 16
        Width = 361
        Height = 9
        Shape = bsTopLine
      end
      object Label13: TLabel
        Left = 8
        Top = 8
        Width = 55
        Height = 13
        Caption = 'Monitor/Inv'
      end
      object Label9: TLabel
        Left = 8
        Top = 32
        Width = 56
        Height = 13
        Caption = 'run_mode'
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -11
        Font.Name = 'MS Sans Serif'
        Font.Style = [fsBold]
        ParentFont = False
      end
      object Label10: TLabel
        Left = 72
        Top = 32
        Width = 21
        Height = 13
        Caption = '- - - -'
      end
      object Label11: TLabel
        Left = 200
        Top = 32
        Width = 58
        Height = 13
        Caption = 'grid_voltage'
      end
      object Label12: TLabel
        Left = 280
        Top = 32
        Width = 21
        Height = 13
        Caption = '- - - -'
      end
      object Label14: TLabel
        Left = 200
        Top = 48
        Width = 55
        Height = 13
        Caption = 'inv_voltage'
      end
      object Label15: TLabel
        Left = 280
        Top = 48
        Width = 21
        Height = 13
        Caption = '- - - -'
      end
      object Label16: TLabel
        Left = 200
        Top = 64
        Width = 53
        Height = 13
        Caption = 'inv_current'
      end
      object Label17: TLabel
        Left = 280
        Top = 64
        Width = 21
        Height = 13
        Caption = '- - - -'
      end
      object Label18: TLabel
        Left = 200
        Top = 88
        Width = 56
        Height = 13
        Caption = 'bat_voltage'
      end
      object Label19: TLabel
        Left = 280
        Top = 88
        Width = 21
        Height = 13
        Caption = '- - - -'
      end
      object Label20: TLabel
        Left = 200
        Top = 104
        Width = 72
        Height = 13
        Caption = 'charge_current'
      end
      object Label21: TLabel
        Left = 280
        Top = 104
        Width = 21
        Height = 13
        Caption = '- - - -'
      end
      object Label22: TLabel
        Left = 200
        Top = 120
        Width = 59
        Height = 13
        Caption = 'load_current'
      end
      object Label23: TLabel
        Left = 280
        Top = 120
        Width = 21
        Height = 13
        Caption = '- - - -'
      end
      object Label25: TLabel
        Left = 336
        Top = 32
        Width = 29
        Height = 13
        Caption = 'temp1'
      end
      object Label26: TLabel
        Left = 376
        Top = 32
        Width = 21
        Height = 13
        Caption = '- - - -'
      end
      object Label27: TLabel
        Left = 336
        Top = 48
        Width = 29
        Height = 13
        Caption = 'temp2'
      end
      object Label28: TLabel
        Left = 376
        Top = 48
        Width = 21
        Height = 13
        Caption = '- - - -'
      end
      object Label29: TLabel
        Left = 336
        Top = 72
        Width = 29
        Height = 13
        Caption = 'power'
      end
      object Label30: TLabel
        Left = 376
        Top = 72
        Width = 21
        Height = 13
        Caption = '- - - -'
      end
      object Label31: TLabel
        Left = 8
        Top = 56
        Width = 51
        Height = 13
        Caption = 'warn_flags'
      end
      object Label32: TLabel
        Left = 72
        Top = 56
        Width = 21
        Height = 13
        Caption = '- - - -'
      end
      object Label33: TLabel
        Left = 336
        Top = 96
        Width = 59
        Height = 13
        Caption = 'off_grid_freq'
      end
      object Label34: TLabel
        Left = 408
        Top = 96
        Width = 21
        Height = 13
        Caption = '- - - -'
      end
      object Label35: TLabel
        Left = 16
        Top = 88
        Width = 26
        Height = 13
        Caption = 'fault1'
      end
      object Label36: TLabel
        Left = 72
        Top = 88
        Width = 21
        Height = 13
        Caption = '- - - -'
      end
      object Label37: TLabel
        Left = 16
        Top = 104
        Width = 26
        Height = 13
        Caption = 'fault2'
      end
      object Label38: TLabel
        Left = 72
        Top = 104
        Width = 21
        Height = 13
        Caption = '- - - -'
      end
      object Label39: TLabel
        Left = 16
        Top = 120
        Width = 26
        Height = 13
        Caption = 'fault3'
      end
      object Label40: TLabel
        Left = 72
        Top = 120
        Width = 21
        Height = 13
        Caption = '- - - -'
      end
      object Label49: TLabel
        Left = 8
        Top = 248
        Width = 33
        Height = 13
        Caption = 'Control'
      end
      object Bevel3: TBevel
        Left = 48
        Top = 256
        Width = 385
        Height = 9
        Shape = bsTopLine
      end
      object Label24: TLabel
        Left = 8
        Top = 160
        Width = 57
        Height = 13
        Caption = 'Monitor/Sys'
      end
      object Bevel4: TBevel
        Left = 72
        Top = 168
        Width = 361
        Height = 9
        Shape = bsTopLine
      end
      object Label50: TLabel
        Left = 16
        Top = 184
        Width = 96
        Height = 13
        Caption = 'can_rx_conn_status'
      end
      object Label51: TLabel
        Left = 128
        Top = 184
        Width = 21
        Height = 13
        Caption = '- - - -'
      end
      object Label55: TLabel
        Left = 104
        Top = 32
        Width = 21
        Height = 13
        Caption = '- - - -'
      end
      object Label64: TLabel
        Left = 104
        Top = 56
        Width = 21
        Height = 13
        Caption = '- - - -'
      end
      object Label65: TLabel
        Left = 104
        Top = 88
        Width = 21
        Height = 13
        Caption = '- - - -'
      end
      object Label66: TLabel
        Left = 104
        Top = 104
        Width = 21
        Height = 13
        Caption = '- - - -'
      end
      object Label67: TLabel
        Left = 104
        Top = 120
        Width = 21
        Height = 13
        Caption = '- - - -'
      end
      object Bevel9: TBevel
        Left = 440
        Top = 24
        Width = 9
        Height = 337
        Shape = bsLeftLine
      end
      object Label68: TLabel
        Left = 16
        Top = 200
        Width = 71
        Height = 13
        Caption = 'can_tx_err_cnt'
      end
      object Label69: TLabel
        Left = 128
        Top = 200
        Width = 21
        Height = 13
        Caption = '- - - -'
      end
      object Label70: TLabel
        Left = 16
        Top = 216
        Width = 51
        Height = 13
        Caption = 'can_fail_tx'
      end
      object Label71: TLabel
        Left = 128
        Top = 216
        Width = 21
        Height = 13
        Caption = '- - - -'
      end
      object Label72: TLabel
        Left = 200
        Top = 176
        Width = 39
        Height = 13
        Caption = 'Vin_adc'
      end
      object Label73: TLabel
        Left = 256
        Top = 176
        Width = 21
        Height = 13
        Caption = '- - - -'
      end
      object Label74: TLabel
        Left = 200
        Top = 200
        Width = 28
        Height = 13
        Caption = 'Vin_V'
      end
      object Label75: TLabel
        Left = 256
        Top = 200
        Width = 21
        Height = 13
        Caption = '- - - -'
      end
      object Label76: TLabel
        Left = 504
        Top = 344
        Width = 38
        Height = 13
        Caption = 'Label76'
      end
      object Label77: TLabel
        Left = 456
        Top = 344
        Width = 39
        Height = 13
        Caption = 'mnPack'
      end
      object CheckBox5: TCheckBox
        Left = 464
        Top = 64
        Width = 81
        Height = 17
        Caption = 'MonitorEn'
        TabOrder = 0
      end
      object Button6: TButton
        Left = 464
        Top = 24
        Width = 75
        Height = 25
        Caption = 'Monitor'
        TabOrder = 1
        OnClick = Button6Click
      end
      object Button4: TButton
        Left = 16
        Top = 304
        Width = 75
        Height = 17
        Caption = 'setOn'
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -11
        Font.Name = 'MS Sans Serif'
        Font.Style = [fsBold]
        ParentFont = False
        TabOrder = 2
        OnClick = Button4Click
      end
      object RadioGroup1: TRadioGroup
        Left = 120
        Top = 272
        Width = 137
        Height = 57
        Caption = 'Mode'
        ItemIndex = 0
        Items.Strings = (
          'Grid-Conn-Charge'
          'Grid-Conn-DisCharge')
        TabOrder = 3
      end
      object Button10: TButton
        Left = 16
        Top = 272
        Width = 75
        Height = 17
        Caption = 'setOff'
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clRed
        Font.Height = -11
        Font.Name = 'MS Sans Serif'
        Font.Style = [fsBold]
        ParentFont = False
        TabOrder = 4
        OnClick = Button10Click
      end
      object Button11: TButton
        Left = 16
        Top = 336
        Width = 75
        Height = 17
        Caption = 'setReset'
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -11
        Font.Name = 'MS Sans Serif'
        Font.Style = [fsBold]
        ParentFont = False
        TabOrder = 5
        OnClick = Button11Click
      end
      object Button12: TButton
        Left = 120
        Top = 336
        Width = 75
        Height = 17
        Caption = 'setMode'
        TabOrder = 6
        OnClick = Button12Click
      end
      object RadioGroup2: TRadioGroup
        Left = 272
        Top = 272
        Width = 73
        Height = 57
        Caption = 'Switch'
        ItemIndex = 0
        Items.Strings = (
          'Off'
          'On')
        TabOrder = 7
      end
      object Button13: TButton
        Left = 272
        Top = 336
        Width = 75
        Height = 17
        Caption = 'setSwitch'
        TabOrder = 8
        OnClick = Button13Click
      end
    end
    object TabSheet2: TTabSheet
      Caption = 'Cfg'
      ImageIndex = 1
      object Bevel2: TBevel
        Left = 48
        Top = 16
        Width = 209
        Height = 9
        Shape = bsTopLine
      end
      object Label41: TLabel
        Left = 8
        Top = 8
        Width = 31
        Height = 13
        Caption = 'CfgInv'
      end
      object Label42: TLabel
        Left = 16
        Top = 32
        Width = 132
        Height = 13
        Caption = 'AC_Overvoltage_Protection'
      end
      object Label43: TLabel
        Left = 16
        Top = 56
        Width = 138
        Height = 13
        Caption = 'AC_Undervoltage_Protection'
      end
      object Label44: TLabel
        Left = 16
        Top = 80
        Width = 110
        Height = 13
        Caption = 'AC_Overvoltage_Alarm'
      end
      object Label45: TLabel
        Left = 16
        Top = 104
        Width = 116
        Height = 13
        Caption = 'AC_Undervoltage_Alarm'
      end
      object Label46: TLabel
        Left = 16
        Top = 136
        Width = 98
        Height = 13
        Caption = 'Bat_Charge_Voltage'
      end
      object Label47: TLabel
        Left = 16
        Top = 160
        Width = 96
        Height = 13
        Caption = 'Bat_Charge_Current'
      end
      object Label48: TLabel
        Left = 16
        Top = 184
        Width = 86
        Height = 13
        Caption = 'Bat_Load_Current'
      end
      object Label5: TLabel
        Left = 16
        Top = 216
        Width = 134
        Height = 13
        Caption = 'Bat_Overvoltage_Protection'
      end
      object Label6: TLabel
        Left = 16
        Top = 240
        Width = 140
        Height = 13
        Caption = 'Bat_Undervoltage_Protection'
      end
      object Label7: TLabel
        Left = 16
        Top = 264
        Width = 112
        Height = 13
        Caption = 'Bat_Overvoltage_Alarm'
      end
      object Label8: TLabel
        Left = 16
        Top = 288
        Width = 118
        Height = 13
        Caption = 'Bat_Undervoltage_Alarm'
      end
      object Label52: TLabel
        Left = 8
        Top = 312
        Width = 33
        Height = 13
        Caption = 'CfgSys'
      end
      object Bevel5: TBevel
        Left = 48
        Top = 320
        Width = 209
        Height = 9
        Shape = bsTopLine
      end
      object Label53: TLabel
        Left = 16
        Top = 336
        Width = 81
        Height = 13
        Caption = 'BatEmptyVoltage'
      end
      object Label54: TLabel
        Left = 16
        Top = 360
        Width = 68
        Height = 13
        Caption = 'BatFullVoltage'
      end
      object Bevel6: TBevel
        Left = 264
        Top = 24
        Width = 9
        Height = 345
        Shape = bsLeftLine
      end
      object Label58: TLabel
        Left = 280
        Top = 8
        Width = 103
        Height = 13
        Caption = 'Direct CAN Command'
      end
      object Bevel7: TBevel
        Left = 432
        Top = 24
        Width = 9
        Height = 353
        Shape = bsLeftLine
      end
      object Bevel8: TBevel
        Left = 408
        Top = 16
        Width = 41
        Height = 9
        Shape = bsTopLine
      end
      object Label59: TLabel
        Left = 456
        Top = 8
        Width = 82
        Height = 13
        Caption = 'Cfg set command'
      end
      object Label60: TLabel
        Left = 280
        Top = 312
        Width = 123
        Height = 13
        Caption = 'INSTANT commands only'
      end
      object Label61: TLabel
        Left = 280
        Top = 336
        Width = 134
        Height = 13
        Caption = 'DONT save CFG in EPROM'
      end
      object Label62: TLabel
        Left = 448
        Top = 312
        Width = 94
        Height = 13
        Caption = 'CFG Set commands'
      end
      object Label63: TLabel
        Left = 440
        Top = 336
        Width = 102
        Height = 13
        Caption = 'Save CFG in EPROM'
      end
      object Edit2: TEdit
        Left = 176
        Top = 32
        Width = 49
        Height = 21
        TabOrder = 0
        Text = '258'
      end
      object Edit3: TEdit
        Left = 176
        Top = 56
        Width = 49
        Height = 21
        TabOrder = 1
        Text = '182'
      end
      object Edit4: TEdit
        Left = 176
        Top = 80
        Width = 49
        Height = 21
        TabOrder = 2
        Text = '253'
      end
      object Edit5: TEdit
        Left = 176
        Top = 104
        Width = 49
        Height = 21
        TabOrder = 3
        Text = '187'
      end
      object Edit6: TEdit
        Left = 176
        Top = 136
        Width = 49
        Height = 21
        TabOrder = 4
        Text = '24'
      end
      object Edit7: TEdit
        Left = 176
        Top = 160
        Width = 49
        Height = 21
        TabOrder = 5
        Text = '5'
      end
      object Edit8: TEdit
        Left = 176
        Top = 184
        Width = 49
        Height = 21
        TabOrder = 6
        Text = '5'
      end
      object Edit9: TEdit
        Left = 176
        Top = 216
        Width = 49
        Height = 21
        TabOrder = 7
        Text = '30.5'
      end
      object Edit10: TEdit
        Left = 176
        Top = 240
        Width = 49
        Height = 21
        TabOrder = 8
        Text = '19.5'
      end
      object Edit11: TEdit
        Left = 176
        Top = 264
        Width = 49
        Height = 21
        TabOrder = 9
        Text = '30'
      end
      object Edit12: TEdit
        Left = 176
        Top = 288
        Width = 49
        Height = 21
        TabOrder = 10
        Text = '20'
      end
      object Button5: TButton
        Left = 456
        Top = 40
        Width = 75
        Height = 25
        Caption = 'getCfg'
        TabOrder = 11
        OnClick = Button5Click
      end
      object Button7: TButton
        Left = 456
        Top = 80
        Width = 75
        Height = 25
        Caption = 'setCfg'
        TabOrder = 12
        OnClick = Button7Click
      end
      object Button9: TButton
        Left = 456
        Top = 120
        Width = 75
        Height = 25
        Caption = 'saveCfg'
        TabOrder = 13
        OnClick = Button9Click
      end
      object Button14: TButton
        Left = 288
        Top = 136
        Width = 105
        Height = 25
        Caption = 'setCharging'
        TabOrder = 14
        OnClick = Button14Click
      end
      object Button15: TButton
        Left = 288
        Top = 184
        Width = 105
        Height = 25
        Caption = 'setDisCharging'
        TabOrder = 15
        OnClick = Button15Click
      end
      object Edit13: TEdit
        Left = 112
        Top = 336
        Width = 49
        Height = 21
        TabOrder = 16
        Text = '20.0'
      end
      object Edit14: TEdit
        Left = 112
        Top = 360
        Width = 49
        Height = 21
        TabOrder = 17
        Text = '30.0'
      end
      object CheckBox4: TCheckBox
        Left = 176
        Top = 336
        Width = 73
        Height = 17
        Caption = 'AutoStart'
        TabOrder = 18
      end
      object Button17: TButton
        Left = 288
        Top = 32
        Width = 105
        Height = 25
        Caption = 'setAC_Protec'
        TabOrder = 19
        OnClick = Button17Click
      end
      object Button18: TButton
        Left = 288
        Top = 80
        Width = 105
        Height = 25
        Caption = 'setAC_Alarm'
        TabOrder = 20
        OnClick = Button18Click
      end
      object Button19: TButton
        Left = 288
        Top = 224
        Width = 105
        Height = 25
        Caption = 'setDC_Protec'
        TabOrder = 21
        OnClick = Button19Click
      end
      object Button20: TButton
        Left = 288
        Top = 264
        Width = 105
        Height = 25
        Caption = 'setDC_Alarm'
        TabOrder = 22
        OnClick = Button20Click
      end
      object CheckBox7: TCheckBox
        Left = 176
        Top = 360
        Width = 73
        Height = 17
        Caption = 'SoundOn'
        TabOrder = 23
      end
    end
    object TabSheet3: TTabSheet
      Caption = 'BusMonitor'
      ImageIndex = 2
      object Label56: TLabel
        Left = 408
        Top = 64
        Width = 41
        Height = 13
        Caption = 'PackCnt'
      end
      object Label57: TLabel
        Left = 464
        Top = 64
        Width = 21
        Height = 13
        Caption = '- - - -'
      end
      object Memo1: TMemo
        Left = 16
        Top = 16
        Width = 281
        Height = 345
        ScrollBars = ssVertical
        TabOrder = 0
      end
      object Button8: TButton
        Left = 320
        Top = 16
        Width = 75
        Height = 25
        Caption = 'canMonitor'
        TabOrder = 1
        OnClick = Button8Click
      end
      object CheckBox6: TCheckBox
        Left = 408
        Top = 16
        Width = 89
        Height = 17
        Caption = 'canMonEn'
        TabOrder = 2
      end
      object Button16: TButton
        Left = 320
        Top = 64
        Width = 75
        Height = 25
        Caption = 'Reset'
        TabOrder = 3
        OnClick = Button16Click
      end
    end
  end
end
