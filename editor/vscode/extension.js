const vscode = require('vscode');

const LANGUAGE_IDS = { knr:'ellinika-c-knr', c89:'ellinika-c-c89', c90:'ellinika-c-c90', c95:'ellinika-c-c95', c99:'ellinika-c-c99', c11:'ellinika-c-c11', c17:'ellinika-c-c17', c23:'ellinika-c', c2y:'ellinika-c-c2y' };
const INCLUDE_RE = /^\s*#\s*include\b.*(?:ellinika-c\/|ελληνικά\.h|ellinika\.h)/;

function configuredStandard() {
    const value = String(vscode.workspace.getConfiguration('ellinikaC').get('standard', 'c23')).toLowerCase();
    return Object.prototype.hasOwnProperty.call(LANGUAGE_IDS, value) ? value : 'c23';
}

function looksLikeEllinikaC(document) {
    if (!document || document.isUntitled && document.lineCount === 0) return false;
    const count = Math.min(document.lineCount, 120);
    for (let i = 0; i < count; i++) {
        if (INCLUDE_RE.test(document.lineAt(i).text)) return true;
    }
    return false;
}

async function applyDetectedLanguage(document) {
    if (!document || document.languageId !== 'c') return;
    if (!looksLikeEllinikaC(document)) return;
    await vscode.languages.setTextDocumentLanguage(document, LANGUAGE_IDS[configuredStandard()]);
}

async function selectStandard() {
    const editor = vscode.window.activeTextEditor;
    if (!editor) return;
    const chosen = await vscode.window.showQuickPick([
        {label:'K&R', value:'knr'}, {label:'C89', value:'c89'}, {label:'C90', value:'c90'}, {label:'C95', value:'c95'}, {label:'C99', value:'c99'}, {label:'C11', value:'c11'}, {label:'C17', value:'c17'}, {label:'C23', value:'c23'}, {label:'C2y (draft)', value:'c2y'}
    ], {placeHolder:'Ελληνικά-C historical/standard highlighting profile'});
    if (!chosen) return;
    await vscode.languages.setTextDocumentLanguage(editor.document, LANGUAGE_IDS[chosen.value]);
}

function activate(context) {
    context.subscriptions.push(vscode.commands.registerCommand('ellinikaC.selectStandard', selectStandard));
    context.subscriptions.push(vscode.workspace.onDidOpenTextDocument(doc => { void applyDetectedLanguage(doc); }));
    context.subscriptions.push(vscode.workspace.onDidSaveTextDocument(doc => { void applyDetectedLanguage(doc); }));
    for (const doc of vscode.workspace.textDocuments) void applyDetectedLanguage(doc);
}

function deactivate() {}
module.exports = { activate, deactivate };
