# Neovim C++ Setup & Cross-Platform Migration Guide (`nvimc++setup.md`)

Complete, lossless snapshot of this LazyVim + C++17 + Ghostty configuration as of **2026-12-27**, structured so **any `agy` session on macOS, Linux, or Windows** can inspect the target machine, adapt OS-specific parts, apply every setting verbatim, and verify everything works.

> **Quick prompt to give `agy` on a new machine:**
> *"Read `nvimc++setup.md` completely, inspect this OS/terminal/compiler environment, replicate every setting, plugin, snippet, keymap, and terminal option (adapting only OS-specific paths/shells/modifiers described in Section 5), and run the verification checklist in Section 7."*

---

## 1. Reference Environment & Prerequisites

Reference machine (macOS Apple Silicon):

| Component | Reference Version / Path |
| --- | --- |
| **OS** | macOS (Apple Silicon) |
| **Neovim** | `NVIM v0.13.0` (`/opt/homebrew/bin/nvim`, LuaJIT `2.1.1795877850`) |
| **Config Framework** | LazyVim (`lazyvim.json` `version: 8`, `news.NEWS.md: "12201"`) |
| **C++ Compiler** | Homebrew GNU `g++-16` (`/opt/homebrew/bin/g++-16` → GCC `16.2.0`, required for `<bits/stdc++.h>`) |
| **LSP** | `clangd` (installed via Mason: `~/.local/share/nvim/mason/bin/clangd`) |
| **CLI Search Tools** | `fzf` (`/opt/homebrew/bin/fzf`), `rg` (`/opt/homebrew/bin/rg`), `fd` (`/opt/homebrew/bin/fd`), `git` |
| **Terminal** | Ghostty `1.4.0` (`/Users/shubham/.local/bin/ghostty`) |
| **Font** | `JetBrainsMono Nerd Font Mono` (size `17`) |

---

## 2. Config Directory Layout

Target Neovim config directory:
- **macOS / Linux:** `~/.config/nvim/`
- **Windows:** `%LOCALAPPDATA%\nvim\`

```text
nvim/
├── init.lua
├── lazyvim.json
├── stylua.toml
├── .neoconf.json
├── snippets/
│   └── cpp.json
└── lua/
    ├── config/
    │   ├── autocmds.lua
    │   ├── keymaps.lua
    │   ├── lazy.lua
    │   └── options.lua
    └── plugins/
        ├── blink.lua
        ├── clangd.lua
        ├── colorscheme.lua
        ├── dashboard.lua
        ├── flash.lua
        ├── markdown.lua
        ├── mason.lua
        ├── neo-tree.lua
        └── scrollbar.lua
```

*(Note: `lua/config/keymaps.lua.bak` is an obsolete backup and `lua/plugins/example.lua` is LazyVim's disabled stub returning `{}` — neither needs to be copied. `CHEATSHEET.md` / `CHEATSHEET.png` are optional assets used by the dashboard `C` button.)*

---

## 3. Exact Neovim Configuration Files

### `init.lua`

```lua
-- bootstrap lazy.nvim, LazyVim and your plugins
require("config.lazy")
```

### `stylua.toml`

```toml
indent_type = "Spaces"
indent_width = 2
column_width = 120
```

### `lazyvim.json`

Enables 6 LazyVim extras: `coding.blink`, `dap.core`, `editor.fzf`, `editor.neo-tree`, `lang.clangd`, `lang.markdown`.

```json
{
  "extras": [
    "lazyvim.plugins.extras.coding.blink",
    "lazyvim.plugins.extras.dap.core",
    "lazyvim.plugins.extras.editor.fzf",
    "lazyvim.plugins.extras.editor.neo-tree",
    "lazyvim.plugins.extras.lang.clangd",
    "lazyvim.plugins.extras.lang.markdown"
  ],
  "news": {
    "NEWS.md": "12201"
  },
  "version": 8
}
```

### `.neoconf.json`

```json
{
  "neodev": {
    "library": {
      "enabled": true,
      "plugins": true
    }
  },
  "neoconf": {
    "plugins": {
      "lua_ls": {
        "enabled": true
      }
    }
  }
}
```

### `lua/config/lazy.lua`

```lua
local lazypath = vim.fn.stdpath("data") .. "/lazy/lazy.nvim"
if not (vim.uv or vim.loop).fs_stat(lazypath) then
  local lazyrepo = "https://github.com/folke/lazy.nvim.git"
  local out = vim.fn.system({ "git", "clone", "--filter=blob:none", "--branch=stable", lazyrepo, lazypath })
  if vim.v.shell_error ~= 0 then
    vim.api.nvim_echo({
      { "Failed to clone lazy.nvim:\n", "ErrorMsg" },
      { out, "WarningMsg" },
      { "\nPress any key to exit..." },
    }, true, {})
    vim.fn.getchar()
    os.exit(1)
  end
end
vim.opt.rtp:prepend(lazypath)

require("lazy").setup({
  spec = {
    -- add LazyVim and import its plugins
    { "LazyVim/LazyVim", import = "lazyvim.plugins" },
    -- import/override with your plugins
    { import = "plugins" },
  },
  defaults = {
    -- By default, only LazyVim plugins will be lazy-loaded. Your custom plugins will load during startup.
    -- If you know what you're doing, you can set this to `true` to have all your custom plugins lazy-loaded by default.
    lazy = false,
    -- It's recommended to leave version=false for now, since a lot the plugin that support versioning,
    -- have outdated releases, which may break your Neovim install.
    version = false, -- always use the latest git commit
    -- version = "*", -- try installing the latest stable version for plugins that support semver
  },
  install = { colorscheme = { "tokyonight", "habamax" } },
  checker = {
    enabled = true, -- check for plugin updates periodically
    notify = false, -- notify on update
  }, -- automatically check for plugin updates
  performance = {
    rtp = {
      -- disable some rtp plugins
      disabled_plugins = {
        "gzip",
        -- "matchit",
        -- "matchparen",
        -- "netrwPlugin",
        "tarPlugin",
        "tohtml",
        "tutor",
        "zipPlugin",
      },
    },
  },
})
```

### `lua/config/options.lua`

Uses LazyVim defaults (native shell `/bin/zsh` on macOS).

```lua
-- Options are automatically loaded before lazy.nvim startup
-- Default options that are always set: https://github.com/LazyVim/LazyVim/blob/main/lua/lazyvim/config/options.lua
--
-- Adapted for macOS Apple Silicon (C++ only):
-- Windows-specific `pwsh` shell overrides are omitted so Neovim uses the native macOS shell (`/bin/zsh`).
```

### `lua/config/autocmds.lua`

Disables automatic comment continuation (`//`, `--`, `#`, etc.) when pressing `Enter` (`r`) or `o`/`O` (`o`). Uses a `FileType` autocmd (plus an initial pass over already-loaded buffers) because built-in ftplugins re-add `r`/`o` to `formatoptions` on every filetype load.

```lua
-- Autocmds are automatically loaded on the VeryLazy event
-- Default autocmds that are always set: https://github.com/LazyVim/LazyVim/blob/main/lua/lazyvim/config/autocmds.lua
--
-- Add any additional autocmds here
-- with `vim.api.nvim_create_autocmd`
--
-- Or remove existing autocmds by their group name (which is prefixed with `lazyvim_` for the defaults)
-- e.g. vim.api.nvim_del_augroup_by_name("lazyvim_wrap_spell")

-- Disable automatic comment continuation on Enter (`r`) and `o`/`O` (`o`)
local function strip_comment_formatoptions(buf)
  vim.bo[buf].formatoptions = vim.bo[buf].formatoptions:gsub("[ro]", "")
end

vim.api.nvim_create_autocmd("FileType", {
  group = vim.api.nvim_create_augroup("disable_comment_continuation", { clear = true }),
  pattern = "*",
  callback = function(ev)
    strip_comment_formatoptions(ev.buf)
  end,
})

for _, buf in ipairs(vim.api.nvim_list_bufs()) do
  if vim.api.nvim_buf_is_loaded(buf) then
    strip_comment_formatoptions(buf)
  end
end
```

### `lua/config/keymaps.lua`

Includes every custom behavior added so far:
1. `<leader>r`: Save, compile C++17 with GNU `g++`, run in a floating `Snacks.terminal`, wait for Enter (closes previous runner first).
2. `<A-q>` (`Option+q` / `Alt+q`): Toggle `Snacks.terminal` in **`n`, `t`, `i`, `x`, `s`, `o`** modes (prevents legacy `Esc+q` from starting macro recording in Insert/Visual/Select mode).
3. `<A-w>` (`Option+w` / `Alt+w`): Browser-tab close for buffers/splits in **`n`, `i`, `x`, `s`, `o`** modes. Shows `Save` / `Don't Save` / `Cancel` popup on unsaved files, warns cleanly on unnamed modified files, preserves window layout via `Snacks.bufdelete`, closes non-file splits when another window exists, and leaves `t` mode unmapped so typing in terminal won't close it.
4. `<leader>h`: Open `Snacks.dashboard()`.
5. `:Refresh`, `:Refresh!`, `:refresh` cmdline alias, and `<leader>qr`: Cleanly close Neo-tree and runner terminal, then `:restart` (`!` if bang or already on dashboard).
6. macOS Cmd shortcuts via Ghostty Kitty keyboard protocol:
   - `<D-s>`: Save file (`i`, `x`, `n`, `s`).
   - `<D-a>`: Select All (`n`, `i`, `x`, `s`) — temporarily disables `vim.b[buf].snacks_scroll` for 50ms (generation-guarded against rapid double-taps) and prepends `<Esc>ggVG` with `nvim_feedkeys(..., "ni", false)` so `Snacks.scroll`'s 200ms smooth-scroll animation never truncates fast `Cmd+A` → `Cmd+C` copies.
   - `<D-c>`: Copy selection to system clipboard (`x` → `"+y`), ignored without selection (`n`, `i`, `t` → `<Nop>`).
   - Visual `<BS>` and `<Del>`: Delete selection to black-hole register (`"_d`).

```lua
-- Keymaps are automatically loaded on the VeryLazy event
-- Default keymaps that are always set: https://github.com/LazyVim/LazyVim/blob/main/lua/lazyvim/config/keymaps.lua

local function detect_gnu_gpp()
  local env_cxx = vim.env.CXX
  if env_cxx and env_cxx ~= "" and env_cxx ~= "/usr/bin/g++" and vim.fn.executable(env_cxx) == 1 then
    return env_cxx
  end

  local prefix = vim.env.HOMEBREW_PREFIX or "/opt/homebrew"
  local candidates = vim.fn.glob(prefix .. "/bin/g++-[0-9]*", false, true)
  local best_path, best_ver = nil, -1
  for _, path in ipairs(candidates) do
    local ver = tonumber(path:match("g%+%+%-(%d+)$"))
    if ver and vim.fn.executable(path) == 1 and ver > best_ver then
      best_ver = ver
      best_path = path
    end
  end
  return best_path
end

local runner_term = nil

vim.keymap.set("n", "<leader>r", function()
  local file = vim.fn.expand("%:p")
  if file == "" then
    vim.notify("Save the C++ file before compiling and running.", vim.log.levels.WARN)
    return
  end

  vim.cmd("write")
  local ft = vim.bo.filetype
  if ft ~= "cpp" then
    vim.notify("No run command configured for " .. (ft ~= "" and ft or "unknown"), vim.log.levels.WARN)
    return
  end

  local compiler = detect_gnu_gpp()
  if not compiler then
    vim.notify("Homebrew GNU g++ (e.g., /opt/homebrew/bin/g++-16) not found.", vim.log.levels.ERROR)
    return
  end

  local out = vim.fn.expand("%:p:r")
  local zsh_cmd = string.format(
    "%s -std=c++17 %s -o %s && %s; printf '\\n'; read -r '?Press Enter to close'",
    vim.fn.shellescape(compiler),
    vim.fn.shellescape(file),
    vim.fn.shellescape(out),
    vim.fn.shellescape(out)
  )

  if runner_term and runner_term:buf_valid() then
    runner_term:close()
  end
  runner_term = Snacks.terminal.open({ "/bin/zsh", "-c", zsh_cmd })
end, { desc = "Save, Compile & Run C++ File" })

vim.keymap.set({ "n", "t", "i", "x", "s", "o" }, "<A-q>", function()
  local mode = vim.fn.mode(true)
  if mode:match("^[vV\22sS\19]") or mode:match("^no") then
    vim.api.nvim_feedkeys(vim.api.nvim_replace_termcodes("<Esc>", true, false, true), "nx", false)
  end
  Snacks.terminal(nil, { cwd = LazyVim.root() })
end, { desc = "Terminal (Root Dir)" })

vim.keymap.set({ "n", "i", "x", "s", "o" }, "<A-w>", function()
  local mode = vim.fn.mode(true)
  if mode:match("^[vV\22sS\19]") or mode:match("^no") then
    vim.api.nvim_feedkeys(vim.api.nvim_replace_termcodes("<Esc>", true, false, true), "nx", false)
  end

  local buf = vim.api.nvim_get_current_buf()
  if vim.bo[buf].buftype ~= "" then
    if #vim.api.nvim_tabpage_list_wins(0) > 1 then
      pcall(vim.cmd, "close")
    end
    return
  end

  if vim.bo[buf].modified then
    local name = vim.fn.bufname(buf)
    local label = name ~= "" and vim.fn.fnamemodify(name, ":t") or "[No Name]"
    local ok, choice = pcall(vim.fn.confirm, ("Save changes to %q?"):format(label), "&Save\n&Don't Save\n&Cancel", 1)
    if not ok or choice == 0 or choice == 3 then
      return
    elseif choice == 1 then
      if name == "" then
        vim.notify("File has no name — save it first with :w <filename>", vim.log.levels.WARN)
        return
      end
      local wrote, err = pcall(vim.cmd.write)
      if not wrote then
        vim.notify("Could not save: " .. tostring(err), vim.log.levels.ERROR)
        return
      end
    end
  end

  if mode:match("^i") then
    vim.cmd("stopinsert")
  end
  Snacks.bufdelete({ buf = buf, force = true })
end, { desc = "Close Buffer / Window" })

vim.keymap.set("n", "<leader>h", function()
  Snacks.dashboard()
end, { desc = "Dashboard" })

local function refresh_nvim(bang)
  if package.loaded["neo-tree"] then
    pcall(vim.cmd, "Neotree close")
  end
  if runner_term and runner_term:buf_valid() then
    runner_term:close()
  end
  local on_dashboard = vim.bo.filetype == "snacks_dashboard" and #vim.fn.getbufinfo({ buflisted = 1 }) == 0
  vim.cmd("restart" .. ((bang or on_dashboard) and "!" or ""))
end

vim.api.nvim_create_user_command("Refresh", function(opts)
  refresh_nvim(opts.bang)
end, { bang = true, desc = "Restart Neovim cleanly (! for fresh dashboard)" })

vim.keymap.set("ca", "refresh", function()
  return (vim.fn.getcmdtype() == ":" and vim.fn.getcmdline() == "refresh") and "Refresh" or "refresh"
end, { expr = true, desc = "Alias :refresh to :Refresh" })

vim.keymap.set("n", "<leader>qr", function()
  refresh_nvim(false)
end, { desc = "Restart / Refresh Neovim" })

-- macOS Cmd shortcuts via Ghostty Kitty keyboard protocol (<D-...>)
vim.keymap.set({ "i", "x", "n", "s" }, "<D-s>", "<cmd>w<cr><esc>", { desc = "Save File" })

local select_all_scroll_restore = {}

vim.keymap.set({ "n", "i", "x", "s" }, "<D-a>", function()
  local buf = vim.api.nvim_get_current_buf()
  local entry = select_all_scroll_restore[buf]
  if not entry then
    entry = { prev = vim.b[buf].snacks_scroll, gen = 0 }
    select_all_scroll_restore[buf] = entry
  end
  entry.gen = entry.gen + 1
  local gen = entry.gen
  vim.b[buf].snacks_scroll = false
  vim.api.nvim_feedkeys(vim.api.nvim_replace_termcodes("<Esc>ggVG", true, false, true), "ni", false)
  vim.defer_fn(function()
    if entry.gen ~= gen then
      return
    end
    select_all_scroll_restore[buf] = nil
    if vim.api.nvim_buf_is_valid(buf) then
      vim.b[buf].snacks_scroll = entry.prev
    end
  end, 50)
end, { desc = "Select All" })

vim.keymap.set("x", "<D-c>", '"+y', { desc = "Copy to Clipboard" })
vim.keymap.set({ "n", "i", "t" }, "<D-c>", "<Nop>", { desc = "Ignore Cmd+C without selection" })
vim.keymap.set("x", "<BS>", '"_d', { desc = "Delete Selection" })
vim.keymap.set("x", "<Del>", '"_d', { desc = "Delete Selection" })
```

### `lua/plugins/blink.lua`

- Boosts the custom `#include` C++17 boilerplate snippet score by `+20`.
- Keeps `preset = "enter"` (`Enter` accepts) and adds `Tab` / `Shift+Tab` to traverse completion items (`select_next` / `select_prev`), falling back to snippets / AI actions / normal Tab when the completion menu is closed.

```lua
return {
  {
    "saghen/blink.cmp",
    opts = function(_, opts)
      opts.sources = opts.sources or {}
      opts.sources.providers = opts.sources.providers or {}
      local snippets = opts.sources.providers.snippets or {}
      local prev_transform = snippets.transform_items

      snippets.transform_items = function(ctx, items)
        items = prev_transform and prev_transform(ctx, items) or items
        for _, item in ipairs(items) do
          if item.label == "#include" and item.description == "C++17 bits/stdc++.h boilerplate" then
            item.score_offset = (item.score_offset or 0) + 20
          end
        end
        return items
      end

      opts.sources.providers.snippets = snippets

      opts.keymap = opts.keymap or {}
      opts.keymap["<Tab>"] = {
        "select_next",
        LazyVim.cmp.map({ "snippet_forward", "ai_nes", "ai_accept" }),
        "fallback",
      }
      opts.keymap["<S-Tab>"] = {
        "select_prev",
        "snippet_backward",
        "fallback",
      }
    end,
  },
}
```

### `lua/plugins/clangd.lua`

Adds `--query-driver` so `clangd` discovers GNU `g++`'s standard library headers (including `<bits/stdc++.h>`).

```lua
return {
  {
    "neovim/nvim-lspconfig",
    opts = function(_, opts)
      opts.servers = opts.servers or {}
      opts.servers.clangd = opts.servers.clangd or {}
      opts.servers.clangd.cmd = opts.servers.clangd.cmd
        or {
          "clangd",
          "--background-index",
          "--clang-tidy",
          "--header-insertion=iwyu",
          "--completion-style=detailed",
          "--function-arg-placeholders",
          "--fallback-style=llvm",
        }

      local query_driver = "--query-driver=" .. (vim.env.HOMEBREW_PREFIX or "/opt/homebrew") .. "/bin/g++-*"
      if not vim.tbl_contains(opts.servers.clangd.cmd, query_driver) then
        table.insert(opts.servers.clangd.cmd, query_driver)
      end
    end,
  },
}
```

### `lua/plugins/colorscheme.lua`

```lua
return {
  {
    "LazyVim/LazyVim",
    opts = {
      colorscheme = "catppuccin-mocha",
    },
  },
}
```

### `lua/plugins/dashboard.lua`

Enables `Snacks.image`, sets custom `AUTU8M` ASCII header, and inserts a `C` **Cheatsheet** button right after `c` (Config).

```lua
return {
  {
    "folke/snacks.nvim",
    opts = function(_, opts)
      opts.image = vim.tbl_deep_extend("force", opts.image or {}, { enabled = true })
      opts.dashboard = opts.dashboard or {}
      opts.dashboard.preset = opts.dashboard.preset or {}

      opts.dashboard.preset.header = [[
 █████╗  ██╗   ██╗ ████████╗ ██╗   ██╗  █████╗  ███╗   ███╗
██╔══██╗ ██║   ██║ ╚══██╔══╝ ██║   ██║ ██╔══██╗ ████╗ ████║
███████║ ██║   ██║    ██║    ██║   ██║ ╚█████╔╝ ██╔████╔██║
██╔══██║ ██║   ██║    ██║    ██║   ██║ ██╔══██╗ ██║╚██╔╝██║
██║  ██║ ╚██████╔╝    ██║    ╚██████╔╝ ╚█████╔╝ ██║ ╚═╝ ██║
╚═╝  ╚═╝  ╚═════╝     ╚═╝     ╚═════╝   ╚════╝  ╚═╝     ╚═╝]]

      opts.dashboard.preset.keys = opts.dashboard.preset.keys or {}

      local cheatsheet_btn = {
        icon = " ",
        key = "C",
        desc = "Cheatsheet",
        action = function()
          local cfg = vim.fn.stdpath("config")
          local png_path = vim.fs.normalize(cfg .. "/CHEATSHEET.png")
          local md_path = vim.fs.normalize(cfg .. "/CHEATSHEET.md")
          local can_image = Snacks.image
            and Snacks.image.supports_terminal
            and Snacks.image.supports_terminal()
          if can_image and vim.uv.fs_stat(png_path) then
            vim.cmd("edit " .. vim.fn.fnameescape(png_path))
          elseif vim.uv.fs_stat(md_path) then
            vim.cmd("edit " .. vim.fn.fnameescape(md_path))
          else
            vim.notify("Cheatsheet not found in " .. cfg, vim.log.levels.ERROR)
          end
        end,
      }

      -- Insert right after the default Config ('c') button to keep all default buttons intact
      local insert_idx = #opts.dashboard.preset.keys + 1
      for i, item in ipairs(opts.dashboard.preset.keys) do
        if item.key == "c" then
          insert_idx = i + 1
          break
        end
      end
      table.insert(opts.dashboard.preset.keys, insert_idx, cheatsheet_btn)
    end,
  },
}
```

### `lua/plugins/flash.lua`

Disables `S` in `n`, `o`, `x` modes so it doesn't collide with normal editing/selection habits.

```lua
return {
  {
    "folke/flash.nvim",
    keys = {
      { "S", mode = { "n", "o", "x" }, false },
    },
  },
}
```

### `lua/plugins/markdown.lua`

Disables `markdown` linting warnings in `nvim-lint`.

```lua
return {
  {
    "mfussenegger/nvim-lint",
    opts = {
      linters_by_ft = {
        markdown = {},
      },
    },
  },
}
```

### `lua/plugins/mason.lua`

```lua
return {
  {
    "mason-org/mason.nvim",
    opts = {
      ensure_installed = {
        "clangd",
        "clang-format",
        "codelldb",
        "lua-language-server",
        "stylua",
        "marksman",
        "markdownlint-cli2",
        "markdown-toc",
        "shfmt",
        "tree-sitter-cli",
      },
    },
  },
}
```

### `lua/plugins/neo-tree.lua`

When pressing `m` (Move) in Neo-tree's filesystem window, places the cursor right **before** the filename (at column `#vim.fn.prompt_getprompt(args.bufnr)`, i.e. after Neo-tree's leading space prompt) so you can immediately type `subdir/` or `../`. Leaves `r` (rename), `a` (add), and all other prompts untouched via a 100ms auto-clearing flag, and preserves LazyVim's `FILE_MOVED` / `FILE_RENAMED` handlers.

```lua
local move_prompt = false

return {
  {
    "nvim-neo-tree/neo-tree.nvim",
    opts = function(_, opts)
      opts.event_handlers = opts.event_handlers or {}
      table.insert(opts.event_handlers, {
        event = "neo_tree_popup_input_ready",
        handler = function(args)
          if not move_prompt then
            return
          end
          move_prompt = false
          local prompt = vim.fn.prompt_getprompt(args.bufnr)
          vim.api.nvim_win_set_cursor(args.winid, { 1, #prompt })
        end,
      })

      opts.filesystem = opts.filesystem or {}
      opts.filesystem.window = opts.filesystem.window or {}
      opts.filesystem.window.mappings = opts.filesystem.window.mappings or {}
      opts.filesystem.window.mappings["m"] = function(state)
        move_prompt = true
        vim.defer_fn(function()
          move_prompt = false
        end, 100)
        require("neo-tree.sources.filesystem.commands").move(state)
      end
    end,
  },
}
```

### `lua/plugins/scrollbar.lua`

```lua
return {
  "petertriho/nvim-scrollbar",
  event = "BufReadPost",
  config = function()
    require("scrollbar").setup()
  end,
}
```

### `snippets/cpp.json`

Custom C++17 snippet (auto-loaded by `friendly-snippets`/LuaSnip/blink from `~/.config/nvim/snippets/`; prioritized `+20` in `lua/plugins/blink.lua`).

```json
{
  "C++ Boilerplate": {
    "prefix": ["#include", "bits", "cpp"],
    "body": [
      "#include <bits/stdc++.h>",
      "using namespace std;",
      "",
      "int main() {",
      "    $0",
      "    return 0;",
      "}"
    ],
    "description": "C++17 bits/stdc++.h boilerplate"
  }
}
```

---

## 4. Terminal Configuration (Ghostty)

File: `~/.config/ghostty/config`

```ini
# Ghostty configuration adapted from Windows Terminal settings.json
font-family = JetBrainsMono Nerd Font Mono
font-size = 17
theme = Catppuccin Mocha
background-opacity = 0.80
background-blur = false
window-padding-x = 0
window-padding-y = 0

copy-on-select = false
cursor-style = bar
shell-integration = zsh

# Required so Neovim Alt/Option mappings (<A-q>, <M-j/k>, <M-n/p>) and fzf Alt bindings work on macOS
macos-option-as-alt = true

# Split parity with Windows Terminal (Alt+Shift+D); Ghostty also preserves Cmd+D (right),
# Cmd+Shift+D (down), Cmd+[/] (prev/next split), Cmd+C/V (native macOS copy/paste).
keybind = alt+shift+d=new_split:right

# Copy Ghostty selection when present; otherwise pass Cmd+C to Neovim (<D-c>)
keybind = performable:super+c=copy_to_clipboard:mixed

# Pass Cmd+A to Neovim (<D-a>) instead of selecting terminal scrollback
keybind = super+a=unbind
```

---

## 5. Cross-Platform Adaptation Guide (for `agy`)

When replicating on another machine, keep all plugin specs, snippets, `autocmds.lua`, `neo-tree.lua`, `blink.lua`, etc. identical and adapt **only** the OS-specific items below:

| Area | macOS (Apple Silicon / Intel) | Linux | Windows (11 + PowerShell / MSYS2) |
| --- | --- | --- | --- |
| **Neovim config dir** | `~/.config/nvim` | `~/.config/nvim` | `%LOCALAPPDATA%\nvim` |
| **GNU `g++` install** | `brew install gcc` (`/opt/homebrew/bin/g++-*` or `/usr/local/bin/g++-*`) | `apt install g++` / `dnf install gcc-c++` / `pacman -S gcc` (`/usr/bin/g++`) | MSYS2 UCRT64 (`pacman -S mingw-w64-ucrt-x86_64-gcc`) or WinLibs MinGW-w64 |
| **`detect_gnu_gpp()` in `keymaps.lua`** | Keep as-is (also check `/usr/local/bin` on Intel Macs) | Allow `/usr/bin/g++` (remove the `~= "/usr/bin/g++"` guard and check `vim.fn.executable("g++") == 1`) | Search `g++.exe` on `PATH` (e.g., `vim.fn.exepath("g++")`, fallback `C:/msys64/ucrt64/bin/g++.exe`) |
| **`<leader>r` runner shell** | `{ "/bin/zsh", "-c", zsh_cmd }` | `{ "/bin/bash", "-c", bash_cmd }` (or `/bin/zsh` if installed; replace zsh `read -r '?Prompt'` with bash `read -rp 'Prompt'`) | Use `pwsh -NoProfile -Command` (and append `.exe` to output path `out`) |
| **`clangd.lua` `--query-driver`** | `--query-driver=/opt/homebrew/bin/g++-*` (or `/usr/local/bin/g++-*` on Intel) | `--query-driver=/usr/bin/g++*` | `--query-driver=C:/msys64/ucrt64/bin/g++.exe` (forward slashes, match actual installed `g++.exe` path) |
| **`options.lua` shell** | Native `/bin/zsh` | Native shell (`$SHELL`) | Configure `pwsh` shell options if desired (or `LazyVim.terminal.setup("pwsh")`) |
| **Modifiers (`<D-...>` vs `<C-...>`)** | `<D-s>`, `<D-a>`, `<D-c>` work via Ghostty Kitty keyboard protocol; `Option` = `<A-...>` (`macos-option-as-alt = true`) | Map Save/Select All/Copy to `<C-s>` (already in LazyVim), `<C-a>` (or keep `<D-a>` if Super is passed), `<C-c>` (only if desired — conflicts with interrupt in Terminal mode!); `Alt` works natively as `<A-...>` | Same as Linux — `<C-s>`, `<C-a>` / `<A-a>`, etc. (Windows Terminal sends `Alt` natively as `<A-...>`, and `<C-c>`/`<C-v>` can be bound via Windows Terminal or Neovim) |
| **Terminal emulator** | Ghostty with `~/.config/ghostty/config` above | Ghostty with same config (ignore `macos-option-as-alt`), or Kitty/WezTerm with `JetBrainsMono Nerd Font Mono`, size `17`, `Catppuccin Mocha`, opacity `0.80`, bar cursor, `alt+shift+d` split | Windows Terminal (`settings.json`) or WezTerm with `JetBrainsMono Nerd Font Mono`, `Catppuccin Mocha`, opacity `0.80`, bar cursor, `alt+shift+d` split, and pass-through for `alt+q`, `alt+w` |
| **Extra CLI tools** | `brew install neovim fzf ripgrep fd` | Install `neovim`, `fzf`, `ripgrep`, `fd-find`, `git`, `curl`, `unzip`, `gcc`, `make` via distro package manager | `winget install Neovim.Neovim junegunn.fzf BurntSushi.ripgrep.MSVC sharkdp.fd Git.Git` |
| **`<leader>qr` / `:Refresh`** | Works on Neovim `>= 0.12` (`:restart`) | Works on Neovim `>= 0.12` (`:restart`) | Works on Neovim `>= 0.12` (`:restart`); on older Neovim versions, notify to reopen manually |

> **Important note on `<leader>r` on macOS/Linux bash:** On macOS `zsh`, `read -r '?Press Enter to close'` works; on Linux `bash`, use `read -r -p 'Press Enter to close'`. On Windows PowerShell, use `Read-Host 'Press Enter to close'`.
>
> **Important note on `<bits/stdc++.h>`:** On macOS, `/usr/bin/g++` is Apple Clang (which lacks `<bits/stdc++.h>`), which is why `detect_gnu_gpp()` skips `/usr/bin/g++` on macOS. On Linux and Windows MinGW, `/usr/bin/g++` / `g++.exe` *is* GNU GCC and includes `<bits/stdc++.h>`.

---

## 6. Keymap & Workflow Reference

| Shortcut | Mode(s) | Action |
| --- | --- | --- |
| `<leader>r` (`Space r`) | Normal | Save, compile C++17 with GNU `g++`, run in floating `Snacks.terminal` |
| `Opt+q` / `Alt+q` (`<A-q>`) | `n`, `t`, `i`, `x`, `s`, `o` | Toggle `Snacks.terminal` (Root Dir); safe from Insert/Visual without triggering macro recording |
| `Opt+w` / `Alt+w` (`<A-w>`) | `n`, `i`, `x`, `s`, `o` | Close current buffer tab (browser-style) with `Save` / `Don't Save` / `Cancel` popup, or close non-file split |
| `Cmd+s` (`<D-s>`) | `i`, `x`, `n`, `s` | Save file |
| `Cmd+a` (`<D-a>`) | `n`, `i`, `x`, `s` | Select entire buffer (bypasses `Snacks.scroll` so instant `Cmd+A` → `Cmd+C` copies all lines) |
| `Cmd+c` (`<D-c>`) | `x` (copy) / `n,i,t` (`<Nop>`) | Copy selection to system clipboard (ignored without selection) |
| `Backspace` / `Delete` | Visual (`x`) | Delete selection without overwriting clipboard (`"_d`) |
| `Tab` / `Shift+Tab` | Insert (blink menu open) | Cycle down / up through completion suggestions (`Enter` accepts; falls back to snippets/AI/indent when closed) |
| `Space Space` / `Space f f` | Normal | Find files by name in project root (`fzf-lua`) |
| `Space f F` | Normal | Find files in `cwd` |
| `Space f r` | Normal | Recent files |
| `Space f b` / `Space ,` | Normal | Search open buffers/tabs |
| `Space f g` | Normal | Find git-tracked files |
| `Space f c` | Normal | Find Neovim config files |
| `Opt+h` / `Opt+i` | `fzf-lua` popup | Toggle hidden / `.gitignore`d files |
| `Space h` | Normal | Open `Snacks.dashboard` |
| `:Refresh` / `:refresh` / `Space q r` | Cmd / Normal | Close Neo-tree & runner, restart Neovim (`:Refresh!` for fresh dashboard) |
| `m` | Neo-tree | Move file/dir with cursor placed **right before** the filename (relative to the file's current folder; use `../` to move up) |
| `x` → `p` | Neo-tree | Cut & paste file(s) or whole folders cleanly (supports `V` Visual selection or multiple `x` presses) |
| `H` | Neo-tree | Toggle hidden & gitignored files |
| `/` | Neo-tree | Filter tree by filename |
| `#include` / `bits` / `cpp` | Insert (C++ snippet) | Expand C++17 `bits/stdc++.h` boilerplate (boosted `+20` in `blink.cmp`) |
| `S` | `n`, `o`, `x` | Disabled in `flash.nvim` |

---

## 7. Verification Checklist (run after migrating)

After writing the files and launching Neovim once so `lazy.nvim` and `mason.nvim` finish installing plugins/tools:

1. **All plugins & Mason tools installed:** Run `:Lazy sync` and verify Mason has `clangd`, `clang-format`, `codelldb`, `lua-language-server`, `stylua`, `marksman`, `markdownlint-cli2`, `markdown-toc`, `shfmt`, `tree-sitter-cli`.
2. **Colorscheme & Dashboard:** Confirm `catppuccin-mocha`, `AUTU8M` header, and `C` Cheatsheet button appear.
3. **C++ LSP & `<bits/stdc++.h>`:** Open a `.cpp` file using `#include <bits/stdc++.h>`, verify `:LspInfo` shows `clangd` attached with `--query-driver=...`, and zero `<bits/stdc++.h>` errors.
4. **Snippet priority:** In Insert mode in a `.cpp` file, type `#include` and confirm the C++17 boilerplate snippet appears at the top.
5. **`blink.cmp` Tab navigation:** Type a prefix with multiple matches; verify `Tab` / `Shift+Tab` move through suggestions, `Enter` accepts, and `Tab` still indents/jumps snippets when closed.
6. **Comment continuation disabled:** Check `:lua print(vim.bo.formatoptions)` in both `.cpp` and `.lua` buffers — neither `r` nor `o` should be present. Pressing `Enter` or `o` after `// comment` or `-- comment` must start a plain line without `//` or `--`.
7. **Neo-tree `m` cursor position:** Press `m` on any file in Neo-tree; verify Insert-mode cursor lands right **before** the first character of the filename (column `1`, after Neo-tree's single-space prompt). Other prompts (`r`, `a`) must still start at the end.
8. **`Option+q` / `Alt+q`:** Press from `n`, `i`, `v`, and `t` modes; verify it toggles `Snacks.terminal` every time and never starts macro recording (`reg_recording() == ""`).
9. **`Option+w` / `Alt+w`:** Verify closing a clean buffer switches tabs without breaking Neo-tree, closing an unsaved buffer shows `Save` / `Don't Save` / `Cancel`, closing an unnamed unsaved buffer and picking `Save` warns cleanly, and closing a non-file split closes only that split.
10. **`Cmd+A` → `Cmd+C` (fast):** On a 100-line file, press `Cmd+A` then `Cmd+C` within 40ms from Normal, Insert (line 50), Visual, and bottom (line 100); verify all 100 lines are copied and `vim.b.snacks_scroll` returns to `nil` afterward.
11. **`<leader>r`:** Save/compile/run a C++17 file with `#include <bits/stdc++.h>` in a floating terminal and confirm output pauses for Enter.
12. **Terminal config:** If using Ghostty, run `ghostty +validate-config` (exit code `0`) and confirm `Option` acts as `Alt`, `super+a` reaches Neovim, and `performable:super+c` copies terminal selection when active or passes `<D-c>` to Neovim otherwise.
