import re
import sublime
import sublime_plugin

INCLUDE_RE = re.compile(r'^\s*#\s*include\b.*(?:ellinika-c/|ελληνικά\.h|ellinika\.h)', re.MULTILINE)
SYNTAXES = {
    'knr': 'Packages/Ellinika-C/Ellinika-C-KNR.sublime-syntax',
    'c89': 'Packages/Ellinika-C/Ellinika-C-C89.sublime-syntax',
    'c90': 'Packages/Ellinika-C/Ellinika-C-C90.sublime-syntax',
    'c95': 'Packages/Ellinika-C/Ellinika-C-C95.sublime-syntax',
    'c99': 'Packages/Ellinika-C/Ellinika-C-C99.sublime-syntax',
    'c11': 'Packages/Ellinika-C/Ellinika-C-C11.sublime-syntax',
    'c17': 'Packages/Ellinika-C/Ellinika-C-C17.sublime-syntax',
    'c23': 'Packages/Ellinika-C/Ellinika-C.sublime-syntax',
    'c2y': 'Packages/Ellinika-C/Ellinika-C-C2Y.sublime-syntax',
}

def configured_standard():
    value = str(sublime.load_settings('Ellinika-C.sublime-settings').get('standard', 'c23')).lower()
    return value if value in SYNTAXES else 'c23'

def looks_like_ellinika(view):
    name = view.file_name() or ''
    if not name.lower().endswith('.c'):
        return False
    last = min(view.size(), view.text_point(min(120, max(0, view.rowcol(view.size())[0])) + 1, 0))
    text = view.substr(sublime.Region(0, last))
    return INCLUDE_RE.search(text) is not None

def apply_detected(view):
    current = view.syntax()
    if current is not None and current.path.startswith('Packages/Ellinika-C/'):
        return
    if looks_like_ellinika(view):
        view.assign_syntax(SYNTAXES[configured_standard()])

class EllinikaCAutoDetect(sublime_plugin.EventListener):
    def on_load_async(self, view):
        apply_detected(view)
    def on_post_save_async(self, view):
        apply_detected(view)

class EllinikaCSetStandardCommand(sublime_plugin.TextCommand):
    def run(self, edit, standard='c23'):
        standard = str(standard).lower()
        if standard in SYNTAXES:
            self.view.assign_syntax(SYNTAXES[standard])
