object Form3: TForm3
  Left = 218
  Top = 151
  BorderStyle = bsDialog
  Caption = #1055#1072#1088#1072#1084#1077#1090#1088#1099' '#1072#1083#1075#1086#1088#1080#1090#1084#1072
  ClientHeight = 393
  ClientWidth = 542
  Color = clBtnFace
  Font.Charset = DEFAULT_CHARSET
  Font.Color = clWindowText
  Font.Height = -11
  Font.Name = 'MS Sans Serif'
  Font.Style = [fsBold]
  OldCreateOrder = False
  Position = poScreenCenter
  OnActivate = FormActivate
  PixelsPerInch = 96
  TextHeight = 13
  object GroupBox1: TGroupBox
    Left = 6
    Top = 8
    Width = 530
    Height = 377
    Caption = #1053#1072#1089#1090#1088#1086#1081#1082#1072' '#1075#1077#1085#1077#1090#1080#1095#1077#1089#1082#1086#1075#1086' '#1072#1083#1075#1086#1088#1080#1090#1084#1072
    Font.Charset = DEFAULT_CHARSET
    Font.Color = clWindowText
    Font.Height = -11
    Font.Name = 'MS Sans Serif'
    Font.Style = []
    ParentFont = False
    TabOrder = 4
    object Label1: TLabel
      Left = 176
      Top = 34
      Width = 98
      Height = 13
      Caption = #1044#1083#1080#1085#1072' '#1093#1088#1086#1084#1086#1089#1086#1084#1099':'
      Font.Charset = DEFAULT_CHARSET
      Font.Color = clWindowText
      Font.Height = -11
      Font.Name = 'MS Sans Serif'
      Font.Style = []
      ParentFont = False
    end
    object Label2: TLabel
      Left = 8
      Top = 34
      Width = 98
      Height = 13
      Caption = #1056#1072#1079#1084#1077#1088' '#1087#1086#1087#1091#1083#1103#1094#1080#1080':'
      Font.Charset = DEFAULT_CHARSET
      Font.Color = clWindowText
      Font.Height = -11
      Font.Name = 'MS Sans Serif'
      Font.Style = []
      ParentFont = False
    end
    object Label5: TLabel
      Left = 368
      Top = 284
      Width = 141
      Height = 13
      Caption = 'c                           '#1087#1086#1082#1086#1083#1077#1085#1080#1103
    end
    object Label4: TLabel
      Left = 368
      Top = 308
      Width = 155
      Height = 13
      Caption = #1087#1086'                      '#1093#1088#1086#1084#1086#1089#1086#1084#1072#1084'('#1077')'
    end
    object RadioGroup3: TRadioGroup
      Left = 344
      Top = 88
      Width = 169
      Height = 97
      Caption = #1042#1099#1073#1086#1088' '#1088#1086#1076#1080#1090#1077#1083#1100#1089#1082#1086#1081' '#1087#1072#1088#1099
      ItemIndex = 0
      Items.Strings = (
        #1053#1072' '#1086#1089#1085#1086#1074#1077' '#1090#1091#1088#1085#1080#1088#1072
        #1055#1072#1085#1084#1080#1082#1089#1080#1103
        #1040#1091#1090#1073#1088#1080#1076#1080#1085#1075
        #1048#1085#1073#1088#1080#1076#1080#1085#1075)
      TabOrder = 0
    end
    object RadioGroup1: TRadioGroup
      Left = 344
      Top = 24
      Width = 169
      Height = 57
      Caption = #1053#1072#1095#1072#1083#1100#1085#1086#1077' '#1088#1072#1089#1087#1088#1077#1076#1077#1083#1077#1085#1080#1077
      Font.Charset = DEFAULT_CHARSET
      Font.Color = clWindowText
      Font.Height = -11
      Font.Name = 'MS Sans Serif'
      Font.Style = []
      ItemIndex = 0
      Items.Strings = (
        #1057#1083#1091#1095#1072#1081#1085#1086#1077
        #1056#1072#1074#1085#1086#1084#1077#1088#1085#1086#1077)
      ParentFont = False
      TabOrder = 1
    end
    object GroupBox2: TGroupBox
      Left = 16
      Top = 88
      Width = 313
      Height = 273
      Caption = #1054#1087#1077#1088#1072#1090#1086#1088#1099' '#1082#1088#1086#1089#1089#1080#1085#1075#1086#1074#1077#1088#1072' '#1080' '#1084#1091#1090#1072#1094#1080#1080
      TabOrder = 2
      object Label3: TLabel
        Left = 15
        Top = 120
        Width = 130
        Height = 13
        Caption = #1042#1077#1088#1086#1103#1090#1085#1086#1089#1090#1100' '#1084#1091#1090#1072#1094#1080#1080' (%):'
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -11
        Font.Name = 'MS Sans Serif'
        Font.Style = []
        ParentFont = False
      end
      object Label6: TLabel
        Left = 16
        Top = 42
        Width = 111
        Height = 13
        Caption = #1063#1080#1089#1083#1086' "'#1073#1088#1072#1095#1085#1099#1093'" '#1087#1072#1088':'
      end
      object RadioGroup2: TRadioGroup
        Left = 16
        Top = 160
        Width = 177
        Height = 97
        Caption = #1058#1080#1087' '#1082#1088#1086#1089#1089#1080#1085#1075#1086#1074#1077#1088#1072
        ItemIndex = 0
        Items.Strings = (
          #1054#1076#1085#1086#1090#1086#1095#1077#1095#1085#1099#1081
          #1044#1074#1091#1093#1090#1086#1095#1077#1095#1085#1099#1081)
        TabOrder = 0
      end
      object Edit3: TEdit
        Left = 152
        Top = 116
        Width = 41
        Height = 21
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -11
        Font.Name = 'MS Sans Serif'
        Font.Style = []
        ParentFont = False
        TabOrder = 1
        Text = '20'
      end
      object Edit4: TEdit
        Left = 152
        Top = 40
        Width = 41
        Height = 21
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -11
        Font.Name = 'MS Sans Serif'
        Font.Style = []
        ParentFont = False
        TabOrder = 2
        Text = '10'
      end
    end
    object RadioGroup4: TRadioGroup
      Left = 344
      Top = 192
      Width = 169
      Height = 57
      Caption = #1052#1077#1093#1072#1085#1080#1079#1084' '#1086#1090#1073#1086#1088#1072
      ItemIndex = 0
      Items.Strings = (
        #1069#1083#1080#1090#1085#1099#1081
        #1053#1072' '#1086#1089#1085#1086#1074#1077' "'#1088#1091#1083#1077#1090#1082#1080'"')
      TabOrder = 3
    end
    object CheckBox1: TCheckBox
      Left = 344
      Top = 256
      Width = 169
      Height = 17
      Caption = #1092#1080#1082#1089#1080#1088#1086#1074#1072#1090#1100' '#1093#1086#1088#1086#1096#1080#1077' '#1089#1093#1077#1084#1099
      TabOrder = 4
    end
    object Edit5: TEdit
      Left = 392
      Top = 280
      Width = 49
      Height = 21
      TabOrder = 5
      Text = '4'
    end
    object Edit6: TEdit
      Left = 392
      Top = 304
      Width = 49
      Height = 21
      TabOrder = 6
      Text = '10'
    end
  end
  object Edit1: TEdit
    Left = 288
    Top = 40
    Width = 41
    Height = 21
    Font.Charset = DEFAULT_CHARSET
    Font.Color = clWindowText
    Font.Height = -11
    Font.Name = 'MS Sans Serif'
    Font.Style = []
    ParentFont = False
    TabOrder = 0
    Text = '10'
  end
  object Edit2: TEdit
    Left = 120
    Top = 40
    Width = 41
    Height = 21
    Font.Charset = DEFAULT_CHARSET
    Font.Color = clWindowText
    Font.Height = -11
    Font.Name = 'MS Sans Serif'
    Font.Style = []
    ParentFont = False
    TabOrder = 1
    Text = '10'
  end
  object Button1: TButton
    Left = 352
    Top = 344
    Width = 81
    Height = 25
    Caption = #1054#1050
    Font.Charset = DEFAULT_CHARSET
    Font.Color = clWindowText
    Font.Height = -11
    Font.Name = 'MS Sans Serif'
    Font.Style = [fsBold]
    ParentFont = False
    TabOrder = 2
    OnClick = Button1Click
  end
  object Button2: TButton
    Left = 440
    Top = 344
    Width = 81
    Height = 25
    Caption = #1054#1090#1084#1077#1085#1072
    Font.Charset = DEFAULT_CHARSET
    Font.Color = clWindowText
    Font.Height = -11
    Font.Name = 'MS Sans Serif'
    Font.Style = [fsBold]
    ModalResult = 2
    ParentFont = False
    TabOrder = 3
    OnClick = Button2Click
  end
end
