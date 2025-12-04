var SS = SpreadsheetApp.openById('1xmz9Eh21_zbpPBQOPfO2zq2CSRKBF5INAc7_s1Oahr8');

function doPost(e) {
  var parsedData;

  try {
    parsedData = JSON.parse(e.postData.contents);
  } catch (err) {
    return ContentService.createTextOutput("Erro ao interpretar JSON: " + err.message);
  }

  if (!parsedData) {
    return ContentService.createTextOutput("Erro: Corpo vazio ou JSON inválido.");
  }

  var sheetName = parsedData.sheet_name || "Sheet1";
  var sheet = SS.getSheetByName(sheetName);
  if (!sheet) {
    return ContentService.createTextOutput("Erro: Aba da planilha '" + sheetName + "' não encontrada.");
  }

  // ==========================
  // TRATAR TEMPERATURA/UMIDADE
  // ==========================
  var temperatura = null;
  var umidade = null;

  // 1) Se vier no formato "values": "25.4,60.2"
  if (parsedData.values) {
    var parts = String(parsedData.values).split(",");
    if (parts.length > 0) temperatura = parts[0];
    if (parts.length > 1) umidade = parts[1];
  }

  // 2) Se vier em campos separados: temperatura / umidade
  if (parsedData.temperatura !== undefined && parsedData.temperatura !== null) {
    temperatura = parsedData.temperatura;
  }
  if (parsedData.umidade !== undefined && parsedData.umidade !== null) {
    umidade = parsedData.umidade;
  }

  if (temperatura === null) {
    return ContentService.createTextOutput("Erro: temperatura não informada.");
  }


  var command = parsedData.command;

  // Data/hora do próprio Google (Date do servidor / planilha)
  var agora = new Date();

  switch (command) {

    case "insert_row":
      sheet.insertRows(2);
      sheet.getRange("A2").setValue(agora);       
      sheet.getRange("B2").setValue(agora);       
      sheet.getRange("C2").setValue(temperatura); 
      sheet.getRange("D2").setValue(umidade);    
      break;

    case "append_row":
      sheet.appendRow([
        agora,        
        agora,     
        temperatura, 
        umidade       
      ]);
      break;

    default:
      return ContentService.createTextOutput("Erro: comando inválido. Use 'insert_row' ou 'append_row'.");
  }

  SpreadsheetApp.flush();
  return ContentService.createTextOutput("Success");
}
