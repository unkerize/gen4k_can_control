object Form1: TForm1
  Left = 400
  Top = 150
  Width = 720
  Height = 680
  Caption = 'SysMon - charge controller SYS'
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
    Left = 8
    Top = 11
    Width = 19
    Height = 13
    Caption = 'Port'
  end
  object Label2: TLabel
    Left = 322
    Top = 11
    Width = 25
    Height = 13
    Caption = 'Addr:'
  end
  object Label3: TLabel
    Left = 656
    Top = 11
    Width = 20
    Height = 13
    Caption = 'pps:'
  end
  object Label4: TLabel
    Left = 680
    Top = 11
    Width = 24
    Height = 13
    Caption = '0000'
  end
  object ComboBox1: TComboBox
    Left = 36
    Top = 8
    Width = 73
    Height = 21
    Style = csDropDownList
    ItemHeight = 13
    TabOrder = 0
  end
  object Button1: TButton
    Left = 116
    Top = 8
    Width = 45
    Height = 21
    Caption = 'Open'
    TabOrder = 1
    OnClick = Button1Click
  end
  object Button2: TButton
    Left = 166
    Top = 8
    Width = 45
    Height = 21
    Caption = 'Close'
    TabOrder = 2
    OnClick = Button2Click
  end
  object CheckBox1: TCheckBox
    Left = 220
    Top = 10
    Width = 57
    Height = 17
    Caption = 'RxRdy'
    Enabled = False
    TabOrder = 3
  end
  object CheckBox2: TCheckBox
    Left = 278
    Top = 10
    Width = 41
    Height = 17
    Caption = 'Act'
    Enabled = False
    TabOrder = 4
  end
  object Edit1: TEdit
    Left = 352
    Top = 8
    Width = 25
    Height = 21
    TabOrder = 5
    Text = '1'
  end
  object CheckBox3: TCheckBox
    Left = 388
    Top = 10
    Width = 60
    Height = 17
    Caption = 'OnLine'
    TabOrder = 6
    OnClick = CheckBox3Click
  end
  object CheckBox5: TCheckBox
    Left = 452
    Top = 10
    Width = 62
    Height = 17
    Caption = 'Monitor'
    Checked = True
    State = cbChecked
    TabOrder = 7
  end
  object CheckBox4: TCheckBox
    Left = 518
    Top = 10
    Width = 66
    Height = 17
    Caption = 'CSV log'
    TabOrder = 8
    OnClick = CheckBox4Click
  end
  object Button3: TButton
    Left = 588
    Top = 8
    Width = 60
    Height = 21
    Caption = 'Lost'
    TabOrder = 9
    OnClick = Button3Click
  end
  object PageControl1: TPageControl
    Left = 8
    Top = 36
    Width = 696
    Height = 572
    ActivePage = TabSheet1
    TabOrder = 10
    object TabSheet1: TTabSheet
      Caption = 'Monitor'
    end
    object TabSheet2: TTabSheet
      Caption = 'Settings'
      ImageIndex = 1
    end
    object TabSheet3: TTabSheet
      Caption = 'Events'
      ImageIndex = 2
    end
  end
  object StatusBar1: TStatusBar
    Left = 0
    Top = 622
    Width = 704
    Height = 19
    Panels = <
      item
        Width = 480
      end
      item
        Width = 50
      end>
    SimplePanel = False
  end
end
