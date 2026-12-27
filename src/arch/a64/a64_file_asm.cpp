// MIT License, see LICENSE
// Copyright (c) 2026 Rysana, Inc.

#pragma once
#include "arch/x64/att_asm.h"
#include "arch/a64/a64_asm.h"

namespace Ftl {

namespace {

struct A64Item {
    enum Kind { Label, Insn, Align, Quad } kind;
    String text;
    u32 line = 0;
    u64 align = 1;
    u64 quad = 0;
};

static String a64_trim(StringView s) { return String(asm_trim(s)); }

static bool a64_reg(StringView s, u32& n, char& cls) {
    if (usize dot = s.find('.'); dot != StringView::npos) s = s.substr(0, dot);
    if (s == "sp") return n = 31, cls = 'x', true;
    if (s == "xzr" || s == "wzr") return n = 31, cls = s[0], true;
    if (s.size() < 2) return false;
    cls = s[0];
    if (cls != 'x' && cls != 'w' && cls != 'q' && cls != 'd' && cls != 'v' && cls != 's') return false;
    u32 v = 0;
    for (usize i = 1; i < s.size(); ++i) {
        if (s[i] < '0' || s[i] > '9') return false;
        v = v * 10 + u32(s[i] - '0');
    }
    if (v > 31) return false;
    n = v;
    return true;
}

static bool a64_imm(StringView s, i64& v) {
    if (s.starts_with("#")) s.remove_prefix(1);
    return asm_number(s, v);
}

static void a64_emit(String& out, u32 w) {
    for (int k = 0; k < 4; ++k) out.push_back(char(u8(w >> (8 * k))));
}

static u32 a64_ldr_fp(u32 rt, u32 rn, u32 bytes, u32 size_code, u32 opc) {
    return size_code << 30 | 0x3D000000u | opc << 22 | ((bytes) & 0xFFF) << 10 | rn << 5 | rt;
}

}  // namespace

String assemble_a64(StringView text, String& out, Vec<Pair<String, usize>>* labels, usize* failed_line) {
    Vec<A64Item> items;
    u32 line = 0;
    for (StringView raw : asm_split(text, '\n')) {
        ++line;
        StringView s = asm_trim(raw);
        if (s.empty()) continue;
        if (s.starts_with("//") || s.starts_with("@")) continue;
        A64Item it;
        it.line = line;
        if (s.ends_with(":")) {
            it.kind = A64Item::Label;
            it.text = String(asm_trim(s.substr(0, s.size() - 1)));
            items.push_back(std::move(it));
            continue;
        }
        usize sp = s.find_first_of(" \t");
        StringView dir = sp == StringView::npos ? s : s.substr(0, sp);
        StringView arg = sp == StringView::npos ? StringView() : asm_trim(s.substr(sp));
        if (dir == ".globl" || dir == ".global" || dir == ".section" || dir == ".text" || dir == ".subsections_via_symbols"
            || dir == ".p2align" || dir == ".align" || dir == ".balign") {
            if (dir == ".p2align" || dir == ".align" || dir == ".balign") {
                i64 n = 0;
                StringView a = arg.substr(0, arg.find(','));
                if (!asm_number(asm_trim(a), n) || n < 0 || n > 12)
                    return failed_line ? *failed_line = line - 1 : 0, "bad alignment";
                it.kind = A64Item::Align;
                it.align = dir == ".p2align" ? 1ull << n : u64(n ? n : 1);
                items.push_back(std::move(it));
            }
            continue;
        }
        if (dir == ".quad") {
            for (StringView part : asm_split(arg, ',')) {
                i64 v = 0;
                if (!asm_number(asm_trim(part), v))
                    return failed_line ? *failed_line = line - 1 : 0, "bad .quad";
                A64Item q;
                q.kind = A64Item::Quad;
                q.line = line;
                q.quad = u64(v);
                items.push_back(std::move(q));
            }
            continue;
        }
        if (dir.starts_with("."))
            return failed_line ? *failed_line = line - 1 : 0, "unsupported directive " + String(dir);
        it.kind = A64Item::Insn;
        it.text = String(s);
        items.push_back(std::move(it));
    }

    auto fail = [&](u32 ln, const String& why) {
        if (failed_line) *failed_line = ln ? ln - 1 : 0;
        return why;
    };

    // First pass: size and label offsets. Numeric labels keep the latest definition index.
    Vec<usize> off(items.size());
    UnorderedMap<String, usize> named;
    Vec<Pair<String, usize>> numeric;  // name -> item index of definition, in order
    usize pc = 0;
    for (usize i = 0; i < items.size(); ++i) {
        A64Item& it = items[i];
        if (it.kind == A64Item::Align) {
            pc = (pc + it.align - 1) & ~(it.align - 1);
            off[i] = pc;
            continue;
        }
        off[i] = pc;
        if (it.kind == A64Item::Label) {
            if (!it.text.empty() && it.text[0] >= '0' && it.text[0] <= '9') numeric.push_back({it.text, i});
            else named[it.text] = pc;
            if (labels) labels->push_back({it.text, pc});
            continue;
        }
        pc += it.kind == A64Item::Quad ? 8 : 4;
    }

    auto resolve = [&](StringView ref, usize at, usize& target) -> bool {
        if (ref.empty()) return false;
        char dir = 0;
        StringView name = ref;
        if (ref.ends_with("f") || ref.ends_with("b")) {
            dir = ref.back();
            name = ref.substr(0, ref.size() - 1);
        }
        if (!name.empty() && name[0] >= '0' && name[0] <= '9' && dir) {
            bool found = false;
            if (dir == 'f') {
                for (auto& [n, idx] : numeric)
                    if (n == name && off[idx] > at) {
                        target = off[idx], found = true;
                        break;
                    }
            } else {
                for (usize k = numeric.size(); k-- > 0;)
                    if (numeric[k].first == name && off[numeric[k].second] <= at) {
                        target = off[numeric[k].second], found = true;
                        break;
                    }
            }
            return found;
        }
        auto it = named.find(String(ref));
        if (it == named.end()) return false;
        target = it->second;
        return true;
    };

    out.clear();
    pc = 0;
    for (usize i = 0; i < items.size(); ++i) {
        A64Item& it = items[i];
        if (it.kind == A64Item::Align) {
            while (pc % it.align) out.push_back(0), ++pc;
            continue;
        }
        if (it.kind == A64Item::Label) continue;
        if (it.kind == A64Item::Quad) {
            for (int k = 0; k < 8; ++k) out.push_back(char(u8(it.quad >> (8 * k))));
            pc += 8;
            continue;
        }
        String insn = it.text;
        for (char& c : insn)
            if (c == '\t') c = ' ';
        Vec<String> tok;
        {
            StringView rest = asm_trim(insn);
            usize sp = rest.find(' ');
            tok.push_back(String(sp == StringView::npos ? rest : rest.substr(0, sp)));
            rest = sp == StringView::npos ? StringView() : asm_trim(rest.substr(sp));
            int depth = 0;
            String cur;
            for (char c : rest) {
                if (c == '[') ++depth;
                if (c == ']') --depth;
                if (c == ',' && depth == 0) {
                    tok.push_back(a64_trim(cur));
                    cur.clear();
                } else cur.push_back(c);
            }
            if (!a64_trim(cur).empty()) tok.push_back(a64_trim(cur));
        }
        if (tok.empty()) continue;
        String op = tok[0];
        for (char& c : op) c = char(c | 32);
        auto need = [&](usize n) { return tok.size() == n; };
        u32 rd = 0, rn = 0, rm = 0, rt2 = 0;
        char cd = 0, cn = 0, cm = 0, c2 = 0;
        i64 imm = 0;
        u32 word = 0;
        bool ok = false;

        auto reg = [&](usize k, u32& n, char& cls) { return k < tok.size() && a64_reg(tok[k], n, cls); };

        if (op == "ret" && need(1)) word = A64::ret(), ok = true;
        else if ((op == "b" || op == "bl" || op == "b.ne") && need(2)) {
            usize target = 0;
            if (!resolve(tok[1], pc, target)) return fail(it.line, "unknown label " + tok[1]);
            i64 rel = i64(target) - i64(pc);
            if (rel & 3) return fail(it.line, "branch target is not aligned");
            if (op == "b") word = A64::b(rel);
            else if (op == "bl") word = A64::bl(rel);
            else word = A64::b_cond(A64::NE, rel);
            ok = true;
        } else if (op == "cbz" && need(3) && reg(1, rd, cd)) {
            usize target = 0;
            if (!resolve(tok[2], pc, target)) return fail(it.line, "unknown label " + tok[2]);
            word = A64::cbz(cd == 'x', rd, i64(target) - i64(pc));
            ok = true;
        } else if (op == "adr" && need(3) && reg(1, rd, cd)) {
            usize target = 0;
            if (!resolve(tok[2], pc, target)) return fail(it.line, "unknown label " + tok[2]);
            word = A64::adr(rd, i64(target) - i64(pc));
            ok = true;
        } else if ((op == "ldr" || op == "str") && tok.size() >= 3 && reg(1, rd, cd)) {
            if (tok[2][0] != '[') {
                usize target = 0;
                if (op != "ldr" || cd != 'x' || !resolve(tok[2], pc, target))
                    return fail(it.line, "unsupported literal load");
                i64 rel = i64(target) - i64(pc);
                if (rel & 3) return fail(it.line, "literal target is not aligned");
                word = 0x58000000u | (u32(rel >> 2) & 0x7FFFF) << 5 | rd;
                ok = true;
            } else {
                // [rn] or [rn, #imm] or [rn, #imm]! or [sp], #imm handled below for ldp/stp
                String mem;
                for (usize k = 2; k < tok.size(); ++k) mem += tok[k];
                bool pre = mem.ends_with("]!");
                if (!mem.starts_with("[") || (!mem.ends_with("]") && !pre))
                    return fail(it.line, "bad memory operand");
                String inner = mem.substr(1, mem.size() - (pre ? 3 : 2));
                usize comma = inner.find(',');
                String base = comma == String::npos ? inner : inner.substr(0, comma);
                if (!a64_reg(base, rn, cn)) return fail(it.line, "bad base register");
                i64 disp = 0;
                if (comma != String::npos && !a64_imm(asm_trim(inner.substr(comma + 1)), disp))
                    return fail(it.line, "bad displacement");
                if (pre) return fail(it.line, "pre-index ldr/str is not supported");
                bool load = op == "ldr";
                if (cd == 'x' || cd == 'w') {
                    u32 size = cd == 'x' ? 3 : 2;
                    if (disp < 0 || (disp & ((1 << size) - 1))) return fail(it.line, "bad load/store offset");
                    word = A64::ldst_uimm(size, load ? 1 : 0, false, rd, rn, u32(disp));
                } else if (cd == 'q') {
                    if (disp < 0 || disp % 16) return fail(it.line, "bad vector offset");
                    word = (load ? 0x3DC00000u : 0x3D800000u) | (u32(disp / 16) & 0xFFF) << 10 | rn << 5 | rd;
                } else if (cd == 'd') {
                    if (disp < 0 || disp % 8) return fail(it.line, "bad vector offset");
                    word = (load ? 0xFD400000u : 0xFD000000u) | (u32(disp / 8) & 0xFFF) << 10 | rn << 5 | rd;
                } else return fail(it.line, "unsupported load/store register");
                ok = true;
            }
        } else if ((op == "ldp" || op == "stp") && tok.size() >= 4 && reg(1, rd, cd) && reg(2, rt2, c2)) {
            String mem;
            for (usize k = 3; k < tok.size(); ++k) mem += tok[k];
            bool pre = mem.ends_with("]!");
            bool post = false;
            String core = mem;
            i64 disp = 0;
            if (pre) core = mem.substr(0, mem.size() - 1);
            if (!core.starts_with("[") || !core.ends_with("]")) {
                // [sp], #16
                usize rb = mem.find(']');
                if (rb == String::npos) return fail(it.line, "bad pair memory operand");
                core = mem.substr(0, rb + 1);
                String rest = mem.substr(rb + 1);
                if (!rest.empty() && rest[0] == ',') rest.erase(0, 1);
                if (!a64_imm(rest, disp)) return fail(it.line, "bad pair displacement");
                post = true;
            }
            String inner = core.substr(1, core.size() - 2);
            usize comma = inner.find(',');
            String base = comma == String::npos ? inner : inner.substr(0, comma);
            if (!a64_reg(base, rn, cn)) return fail(it.line, "bad pair base");
            if (!post && comma != String::npos && !a64_imm(asm_trim(inner.substr(comma + 1)), disp))
                return fail(it.line, "bad pair displacement");
            if (cd != 'x' || disp % 8) return fail(it.line, "unsupported pair form");
            u32 mode = post ? 1 : pre ? 3 : 2;
            word = A64::ldstp(op == "ldp", false, mode, rd, rt2, rn, i32(disp));
            ok = true;
        } else if ((op == "add" || op == "sub" || op == "subs") && need(4) && reg(1, rd, cd) && reg(2, rn, cn)
                   && (cd == 'x' || cd == 'w')) {
            bool sf = cd == 'x';
            if (reg(3, rm, cm)) {
                if (op == "add") word = A64::add_reg(sf, rd, rn, rm);
                else if (op == "sub") word = A64::sub_reg(sf, rd, rn, rm);
                else word = A64::subs_reg(sf, rd, rn, rm);
                ok = true;
            } else if (a64_imm(tok[3], imm) && imm >= 0 && imm < 4096) {
                if (op == "add") word = A64::add_imm(sf, rd, rn, u32(imm));
                else if (op == "sub") word = A64::sub_imm(sf, rd, rn, u32(imm));
                else word = A64::subs_imm(sf, rd, rn, u32(imm));
                ok = true;
            }
        } else if (op == "mul" && need(4) && reg(1, rd, cd) && reg(2, rn, cn) && reg(3, rm, cm)) {
            word = A64::mul(cd == 'x', rd, rn, rm), ok = true;
        } else if (op == "lsr" && need(4) && reg(1, rd, cd) && reg(2, rn, cn) && a64_imm(tok[3], imm)) {
            word = A64::lsr_imm(cd == 'x', rd, rn, u32(imm)), ok = true;
        } else if (op == "mov" && need(3) && reg(1, rd, cd)) {
            if (reg(2, rm, cm)) word = cd == 'x' && tok[2] == "sp" ? A64::mov_sp(rd, 31) : A64::mov_reg(cd == 'x', rd, rm), ok = true;
            else if (a64_imm(tok[2], imm) && imm >= 0 && imm <= 0xFFFF)
                word = A64::movz(cd == 'x', rd, u32(imm)), ok = true;
        } else if ((op == "fadd" || op == "fsub" || op == "fmul" || op == "fmla" || op == "add") && need(4)
                   && tok[1].contains(".2d") && reg(1, rd, cd) && reg(2, rn, cn) && reg(3, rm, cm)) {
            if (op == "fadd") word = 0x4E60D400u | rm << 16 | rn << 5 | rd;
            else if (op == "fsub") word = 0x4EE0D400u | rm << 16 | rn << 5 | rd;
            else if (op == "fmul") word = 0x6E60DC00u | rm << 16 | rn << 5 | rd;
            else if (op == "fmla") word = 0x4E60CC00u | rm << 16 | rn << 5 | rd;
            else word = 0x4EE08400u | rm << 16 | rn << 5 | rd;
            ok = true;
        } else if (op == "addp" && need(3) && reg(1, rd, cd) && reg(2, rn, cn) && cd == 'd') {
            word = 0x5EF1B800u | rn << 5 | rd, ok = true;
        } else if (op == "movi" && need(3) && reg(1, rd, cd) && tok[1].contains(".2d") && a64_imm(tok[2], imm) && imm == 0) {
            word = 0x6F00E400u | rd, ok = true;
        }
        if (!ok) return fail(it.line, "unsupported instruction '" + it.text + "'");
        a64_emit(out, word);
        pc += 4;
    }
    return {};
}

}
