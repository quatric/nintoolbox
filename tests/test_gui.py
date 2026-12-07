"""Headless GUI regressions: python3 -m unittest discover -s tests -p test_gui.py."""
import importlib.util
from pathlib import Path
import sys
import tempfile
import threading
import time
import unittest
from types import SimpleNamespace
from unittest.mock import Mock, patch

try:
    import tkinter  # noqa: F401
except ImportError as exc:
    raise unittest.SkipTest(f"tkinter unavailable: {exc}")

spec = importlib.util.spec_from_file_location(
    "nintoolbox_gui", Path(__file__).resolve().parents[1] / "nintoolbox.py"
)
gui = importlib.util.module_from_spec(spec)
# Importing tests must not initialize external reporting.
with patch.dict(sys.modules, {"sentry_sdk": None}):
    spec.loader.exec_module(gui)


class Variable:
    def __init__(self, value=""):
        self.value = value

    def get(self):
        return self.value

    def set(self, value):
        self.value = value


class GuiTests(unittest.TestCase):
    def test_reporting_dependency_is_optional(self):
        self.assertIsNone(gui.sentry_sdk)

    def test_drop_paths_use_tcl_list_rules(self):
        for path in ("/tmp/a b", "/tmp/a {b} c", "/tmp/a}b", r"C:\My Games\game.iso"):
            encoded = gui.tk._join((path, "/tmp/second"))
            self.assertEqual(gui._parse_dnd_path(encoded), path)
        self.assertEqual(gui._parse_dnd_path(r"/tmp/a\ b /tmp/c"), "/tmp/a b")
        self.assertEqual(gui._parse_dnd_path(""), "")
        self.assertEqual(gui._parse_dnd_path("{unclosed"), "")

    def test_extra_args_group_quotes_and_keep_hashes(self):
        self.assertEqual(gui._parse_extra_args('--dest "my game.d" --name="a # b"'),
                         ["--dest", "my game.d", "--name=a # b"])
        with self.assertRaises(ValueError):
            gui._parse_extra_args('"unclosed')

    def test_windows_extra_args_keep_backslashes(self):
        with patch.object(gui.os, "name", "nt"):
            self.assertEqual(gui._parse_extra_args(r'--dest "C:\My Games\out"'),
                             ["--dest", r"C:\My Games\out"])

    def test_switching_pack_directory_clears_stale_target(self):
        with tempfile.TemporaryDirectory() as root:
            archive = Path(root) / "game.arc.d"
            plain = Path(root) / "other"
            archive.mkdir()
            plain.mkdir()
            form = SimpleNamespace(pack_input_var=Variable(str(archive)), pack_target_var=Variable())
            gui.NintoolboxGUI.on_pack_input_changed(form)
            self.assertEqual(form.pack_target_var.get(), str(archive)[:-2])
            form.pack_input_var.set(str(plain))
            gui.NintoolboxGUI.on_pack_input_changed(form)
            self.assertEqual(form.pack_target_var.get(), "")

    def test_missing_inputs_clear_stale_destinations(self):
        with tempfile.TemporaryDirectory() as root:
            for prefix, output, method in (
                ("pack", "target", gui.NintoolboxGUI.on_pack_input_changed),
                ("unpack", "outdir", gui.NintoolboxGUI.on_unpack_input_changed),
            ):
                for value in ("", str(Path(root) / "missing")):
                    form = self.make_form()
                    getattr(form, f"{prefix}_input_var").set(value)
                    destination = getattr(form, f"{prefix}_{output}_var")
                    destination.set("previous-output")
                    method(form)
                    self.assertEqual(destination.get(), "")

    def test_directory_suffix_is_recognized_with_trailing_separator(self):
        with tempfile.TemporaryDirectory() as root:
            directory = Path(root) / "game.arc.d"
            directory.mkdir()
            form = self.make_form()
            form.pack_input_var.set(str(directory) + gui.os.sep)
            gui.NintoolboxGUI.on_pack_input_changed(form)
            self.assertEqual(form.pack_target_var.get(), str(directory)[:-2])
            form.unpack_input_var.set(str(directory) + gui.os.sep)
            gui.NintoolboxGUI.on_unpack_input_changed(form)
            self.assertEqual(form.unpack_outdir_var.get(), str(directory))

    def make_form(self):
        form = SimpleNamespace(wszst_path="wszst", with_companion_tool_flags=lambda: [], execute_cmd=Mock())
        for prefix in ("pack", "unpack"):
            for suffix, value in (("input", "-game.arc"), ("extra", '--name "my game"'),
                                  ("overwrite", False), ("auto", False), ("outdir", ""), ("target", "")):
                setattr(form, f"{prefix}_{suffix}_var", Variable(value))
            setattr(form, f"{prefix}_run_btn", Mock())
        return form

    def test_commands_preserve_quoted_args_and_option_like_filenames(self):
        for method in (gui.NintoolboxGUI.run_pack, gui.NintoolboxGUI.run_unpack):
            form = self.make_form()
            method(form)
            cmd = form.execute_cmd.call_args.args[0]
            self.assertEqual(cmd[-4:], ["--name", "my game", "--", "-game.arc"])

    def test_invalid_quotes_do_not_launch_a_process(self):
        for prefix, method in (("pack", gui.NintoolboxGUI.run_pack), ("unpack", gui.NintoolboxGUI.run_unpack)):
            form = self.make_form()
            getattr(form, f"{prefix}_extra_var").set('"unclosed')
            with patch.object(gui.messagebox, "showerror") as error:
                method(form)
                error.assert_called_once()
            form.execute_cmd.assert_not_called()

    def run_child(self, cmd):
        callbacks, logs = [], []
        main_thread = threading.get_ident()

        def after(delay, callback):
            self.assertEqual(threading.get_ident(), main_thread)
            callbacks.append(callback)

        def append(text):
            self.assertEqual(threading.get_ident(), main_thread)
            logs.append(text)

        form = SimpleNamespace(_command_running=False, unpack_run_btn=Mock(), pack_run_btn=Mock(),
                               console=Mock(), wszst_path=sys.executable, after=after, append_console=append)
        gui.NintoolboxGUI.execute_cmd(form, cmd, form.unpack_run_btn)
        self.assertTrue(form._command_running)
        form.unpack_run_btn.config.assert_called_with(state="disabled")
        form.pack_run_btn.config.assert_called_with(state="disabled")
        # A second tab cannot clear the console or start another process.
        gui.NintoolboxGUI.execute_cmd(form, ["must-not-run"], form.pack_run_btn)
        self.assertEqual(form.console.delete.call_count, 1)
        deadline = time.monotonic() + 10
        while callbacks and time.monotonic() < deadline:
            callbacks.pop(0)()
            time.sleep(0.01)
        self.assertFalse(form._command_running)
        form.unpack_run_btn.config.assert_called_with(state="normal")
        form.pack_run_btn.config.assert_called_with(state="normal")
        return "".join(logs)

    def test_child_output_with_invalid_bytes_and_failure_status(self):
        output = self.run_child([sys.executable, "-c", "import os; os.write(1, b'hello\\xff\\n'); raise SystemExit(7)"])
        self.assertIn("hello", output)
        self.assertIn("exit code 7", output)
        self.assertNotIn("Execution error:", output)

    def test_several_commands_run_in_order(self):
        output = self.run_child([[sys.executable, "-c", "print('first')"],
                                 [sys.executable, "-c", "print('second'); raise SystemExit(3)"]])
        self.assertLess(output.index("first"), output.index("second"))
        self.assertIn("exit code 3", output)

    def test_convert_tabs_build_tool_command_lines(self):
        ops = {label: (tool, build, fmts) for _, _, entries in gui.CONVERT_TABS for label, tool, build, fmts in entries}
        tool, build, _ = ops["Texture → PNG"]
        self.assertEqual([tool, *build("/a/b/tex.tpl", "/out", None, ["-v"])],
                         ["wimgt", "DECODE", "-o", "-v", "/a/b/tex.tpl", "--dest", "/out/tex.png"])
        tool, build, fmts = ops["WAV → stream"]
        self.assertEqual(build("/a/song.wav", "/o", "bcstm", []), ["from_wav", "/a/song.wav", "/o/song.bcstm", "--bcstm"])
        self.assertEqual(build("/a/song.wav", "/o", "brstm", []), ["from_wav", "/a/song.wav", "/o/song.brstm"])
        tool, build, fmts = ops["Convert to another image format"]
        self.assertEqual((tool, build("/g/Game.iso", "/o", "wbfs", [])), ("wit", ["COPY", "-o", "/g/Game.iso", "/o/Game.wbfs"]))
        for tool, build, fmts in ops.values():
            for fmt in fmts or [None]:
                self.assertTrue(all(isinstance(a, str) for a in build("/x/in.bin", "/o", fmt, [])))

    def test_missing_executable_restores_buttons(self):
        with tempfile.TemporaryDirectory() as root:
            output = self.run_child([str(Path(root) / "missing")])
        self.assertIn("Execution error:", output)

    def test_bundle_directory_is_available_to_companion_tools(self):
        output = self.run_child([sys.executable, "-c", "import os; print(os.environ['PATH'].split(os.pathsep)[0])"])
        self.assertIn(gui.bundle_dir() + "\n", output)

    def test_companion_tools_are_on_the_child_path(self):
        with tempfile.TemporaryDirectory() as root:
            bundle = Path(root).resolve() / "bundle"
            for relative in ("extra_tools", "project/bin", "../Frameworks/bin"):
                with self.subTest(location=relative):
                    directory = (bundle / relative).resolve()
                    directory.mkdir(parents=True, exist_ok=True)
                    name = "sample-companion.exe" if gui.os.name == "nt" else "sample-companion"
                    tool = directory / name
                    tool.write_text("#!/bin/sh\n")
                    tool.chmod(0o755)
                    with patch.object(gui, "bundle_dir", return_value=str(bundle)):
                        self.assertEqual(gui.find_companion_tool(name, "wszst"), str(tool))
                        output = self.run_child([
                            sys.executable, "-c",
                            "import shutil; print(shutil.which('sample-companion'))",
                        ])
                    self.assertIn(str(tool) + "\n", output)
                    tool.unlink()

    def test_clean_path_strips_quotes_and_braces(self):
        self.assertEqual(gui._clean_path('  "/path/to/game.iso"  '), "/path/to/game.iso")
        self.assertEqual(gui._clean_path("  '/path/to/game.iso'  "), "/path/to/game.iso")
        self.assertEqual(gui._clean_path("  {/path/to/game.iso}  "), "/path/to/game.iso")
        self.assertEqual(gui._clean_path("plain_path.iso"), "plain_path.iso")
        self.assertEqual(gui._clean_path('"'), '"')

    def test_quoted_paths_in_unpack_and_pack_are_cleaned(self):
        with tempfile.TemporaryDirectory() as root:
            archive = Path(root) / "game.arc"
            archive.touch()
            extract_dir = Path(root) / "game.arc.d"
            extract_dir.mkdir()

            form = self.make_form()
            form.unpack_input_var.set(f'"{archive}"')
            gui.NintoolboxGUI.on_unpack_input_changed(form)
            self.assertEqual(form.unpack_outdir_var.get(), f"{archive}.d")

            form.unpack_outdir_var.set(f'"{extract_dir}"')
            gui.NintoolboxGUI.run_unpack(form)
            cmd = form.execute_cmd.call_args.args[0]
            self.assertIn("-d", cmd)
            dest_idx = cmd.index("-d") + 1
            self.assertEqual(cmd[dest_idx], str(extract_dir))
            self.assertEqual(cmd[-1], str(archive))

            form.pack_input_var.set(f'"{extract_dir}"')
            gui.NintoolboxGUI.on_pack_input_changed(form)
            self.assertEqual(form.pack_target_var.get(), str(extract_dir)[:-2])

            form.pack_target_var.set(f'"{archive}"')
            gui.NintoolboxGUI.run_pack(form)
            cmd = form.execute_cmd.call_args.args[0]
            self.assertIn("-d", cmd)
            dest_idx = cmd.index("-d") + 1
            self.assertEqual(cmd[dest_idx], str(archive))
            self.assertEqual(cmd[-1], str(extract_dir))

    def test_install_cli_tools_filters_runtimes_and_copies_assets(self):
        with tempfile.TemporaryDirectory() as root:
            troot = Path(root) / "bundle"
            droot = Path(root) / "install" / "bin"
            troot.mkdir()

            # Executable tools
            wszst = troot / "wszst"
            wszst.write_text("#!/bin/sh\n")
            wszst.chmod(0o755)

            # Runtimes and libraries that must NOT be installed to bin
            python_bin = troot / "Python"
            python_bin.write_text("binary")
            python_bin.chmod(0o755)

            dylib = troot / "libcrypto.3.dylib"
            dylib.write_text("lib")
            dylib.chmod(0o755)

            # Keys and data
            (troot / "keys.txt").write_text("key")
            (troot / "prod.keys").write_text("key")
            wiiu_keys = troot / "wiiu_keys"
            wiiu_keys.mkdir()
            (wiiu_keys / "game.key").write_text("wiiukey")
            (wiiu_keys / "region").mkdir()
            (wiiu_keys / "region" / "nested.key").write_text("nestedkey")

            share = troot / "share"
            share.mkdir()
            (share / "titles.txt").write_text("title")
            (share / "data").mkdir()
            (share / "data" / "nested.txt").write_text("data")
            libraries = troot / "lib" / "nested"
            libraries.mkdir(parents=True)
            (libraries / "dependency.jar").write_text("library")
            installed_libraries = droot / "lib"
            installed_libraries.mkdir(parents=True)
            (installed_libraries / "existing.jar").write_text("keep")

            form = SimpleNamespace(append_console=Mock(), _add_to_path=Mock(return_value="PATH OK"))
            with patch.object(gui, "bundle_dir", return_value=str(troot)), \
                 patch.object(gui.os.path, "expanduser", return_value=str(droot)), \
                 patch.object(gui.messagebox, "showerror") as error, \
                 patch.object(gui.messagebox, "showinfo") as info:
                gui.NintoolboxGUI.install_cli_tools(form)
                error.assert_not_called()
                info.assert_called_once()

            installed_files = set(p.name for p in droot.iterdir())
            self.assertIn("wszst", installed_files)
            self.assertIn("keys.txt", installed_files)
            self.assertIn("prod.keys", installed_files)
            self.assertIn("wiiu_keys", installed_files)
            self.assertNotIn("Python", installed_files)
            self.assertNotIn("libcrypto.3.dylib", installed_files)
            self.assertTrue((droot / "wiiu_keys" / "game.key").is_file())
            self.assertEqual((droot / "wiiu_keys" / "region" / "nested.key").read_text(), "nestedkey")
            self.assertEqual((droot.parent / "share" / "nintoolbox" / "data" / "nested.txt").read_text(), "data")
            self.assertEqual((droot / "lib" / "nested" / "dependency.jar").read_text(), "library")
            self.assertEqual((droot / "lib" / "existing.jar").read_text(), "keep")

    def test_install_cli_tools_can_reinstall_from_destination(self):
        with tempfile.TemporaryDirectory() as root:
            directory = Path(root)
            tool = directory / "wszst"
            tool.write_text("#!/bin/sh\n")
            tool.chmod(0o755)
            (directory / "prod.keys").write_text("key")
            (directory / "lib").mkdir()
            (directory / "lib" / "dependency.jar").write_text("library")
            form = SimpleNamespace(append_console=Mock(), _add_to_path=Mock(return_value="PATH OK"))
            with patch.object(gui, "bundle_dir", return_value=str(directory)), \
                 patch.object(gui.os.path, "expanduser", return_value=str(directory)), \
                 patch.object(gui.messagebox, "showerror") as error, \
                 patch.object(gui.messagebox, "showinfo") as info:
                gui.NintoolboxGUI.install_cli_tools(form)
                error.assert_not_called()
                info.assert_called_once()
            self.assertEqual((directory / "prod.keys").read_text(), "key")
            self.assertEqual((directory / "lib" / "dependency.jar").read_text(), "library")

    def test_windows_install_ignores_directories_and_copies_nested_share(self):
        with tempfile.TemporaryDirectory() as root:
            bundle = Path(root) / "bundle"
            bundle.mkdir()
            (bundle / "wszst.exe").write_text("tool")
            (bundle / "support.dll").write_text("library")
            (bundle / "directory.exe").mkdir()
            (bundle / "python.exe").write_text("runtime")
            (bundle / "share" / "data").mkdir(parents=True)
            (bundle / "share" / "data" / "titles.txt").write_text("titles")
            form = SimpleNamespace(append_console=Mock(), _add_to_path=Mock(return_value="PATH OK"))
            with patch.object(gui, "bundle_dir", return_value=str(bundle)), \
                 patch.object(gui.sys, "platform", "win32"), \
                 patch.dict(gui.os.environ, {"LOCALAPPDATA": root}), \
                 patch.object(gui.messagebox, "showerror") as error, \
                 patch.object(gui.messagebox, "showinfo") as info:
                gui.NintoolboxGUI.install_cli_tools(form)
                error.assert_not_called()
                info.assert_called_once()
            destination = Path(root) / "nintoolbox" / "bin"
            self.assertEqual((destination / "wszst.exe").read_text(), "tool")
            self.assertEqual((destination / "support.dll").read_text(), "library")
            self.assertFalse((destination / "directory.exe").exists())
            self.assertFalse((destination / "python.exe").exists())
            self.assertEqual((destination / "share" / "data" / "titles.txt").read_text(), "titles")

    def test_report_callback_exception_invokes_sentry(self):
        mock_sentry = Mock()
        with patch.object(gui, "sentry_sdk", mock_sentry):
            form = SimpleNamespace()
            exc, val, tb = ValueError, ValueError("err"), None
            gui.NintoolboxGUI.report_callback_exception(form, exc, val, tb)
            mock_sentry.capture_exception.assert_called_once_with((exc, val, tb))


if __name__ == "__main__":
    unittest.main()
