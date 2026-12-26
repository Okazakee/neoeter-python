#pragma once

// UI regression snapshot.
//
// Serializes the CWindowManager window tree as canonical JSON. The snapshot is
// taken from the native widget state, so the same fixture produces the same
// snapshot whichever script runtime (Python or .NET) created the widgets: the
// harness is runtime-agnostic and can be reused for the Python -> C# migration.

#include <Neoeter/Python/Bindings/PythonWindowManager.h>
#include <Neoeter/Python/Bindings/PythonWindow.h>
#include <Neoeter/Python/Bindings/PythonSlotWindow.h>
#include <Neoeter/Python/Bindings/PythonGridSlotWindow.h>

#include <cstdio>
#include <string>

namespace ui_test
{

	inline std::string JsonEscape(const std::string& in)
	{
		std::string out;
		out.reserve(in.size() + 8);
		for (char c : in)
		{
			switch (c)
			{
				case '"': out += "\\\""; break;
				case '\\': out += "\\\\"; break;
				case '\n': out += "\\n"; break;
				case '\r': out += "\\r"; break;
				case '\t': out += "\\t"; break;
				default:
					if (static_cast<unsigned char>(c) < 0x20)
					{
						char buf[8];
						std::snprintf(buf, sizeof(buf), "\\u%04x", static_cast<unsigned char>(c));
						out += buf;
					}
					else
					{
						out += c;
					}
			}
		}
		return out;
	}

	inline std::string WindowTypeName(UI::CWindow* window)
	{
		if (dynamic_cast<UI::CGridSlotWindow*>(window)) return "CGridSlotWindow";
		if (dynamic_cast<UI::CSlotWindow*>(window)) return "CSlotWindow";
		if (dynamic_cast<UI::CTextLine*>(window)) return "CTextLine";
		if (dynamic_cast<UI::CNumberLine*>(window)) return "CNumberLine";
		if (dynamic_cast<UI::CExpandedImageBox*>(window)) return "CExpandedImageBox";
		if (dynamic_cast<UI::CAniImageBox*>(window)) return "CAniImageBox";
		if (dynamic_cast<UI::CImageBox*>(window)) return "CImageBox";
		if (dynamic_cast<UI::CMarkBox*>(window)) return "CMarkBox";
		if (dynamic_cast<UI::CRadioButton*>(window)) return "CRadioButton";
		if (dynamic_cast<UI::CToggleButton*>(window)) return "CToggleButton";
		if (dynamic_cast<UI::CDragButton*>(window)) return "CDragButton";
		if (dynamic_cast<UI::CButton*>(window)) return "CButton";
		if (dynamic_cast<UI::CBox*>(window)) return "CBox";
		if (dynamic_cast<UI::CBar*>(window)) return "CBar";
		if (dynamic_cast<UI::CLine*>(window)) return "CLine";
		if (dynamic_cast<UI::CBar3D*>(window)) return "CBar3D";
		if (dynamic_cast<UI::CLayer*>(window)) return "CLayer";
		return "CWindow";
	}

	inline std::string WindowJson(UI::CWindow* window)
	{
		std::string json = "{";
		json += "\"type\":\"" + WindowTypeName(window) + "\"";
		json += ",\"name\":\"" + JsonEscape(window->GetName()) + "\"";
		json += ",\"x\":" + std::to_string(window->GetPositionX());
		json += ",\"y\":" + std::to_string(window->GetPositionY());
		json += ",\"width\":" + std::to_string(window->GetWidth());
		json += ",\"height\":" + std::to_string(window->GetHeight());
		json += ",\"show\":" + std::string(window->IsShow() ? "true" : "false");
		json += ",\"flags\":" + std::to_string(window->GetFlag());
		json += ",\"hAlign\":" + std::to_string(window->GetHorizontalAlign());
		json += ",\"vAlign\":" + std::to_string(window->GetVerticalAlign());
		json += ",\"parent\":\"" +
				JsonEscape(window->GetParentWindow() ? window->GetParentWindow()->GetName() : "") + "\"";
		json += ",\"children\":" + std::to_string(window->GetChildCount());
		if (auto* text = dynamic_cast<UI::CTextLine*>(window))
			json += ",\"text\":\"" + JsonEscape(text->GetText() ? text->GetText() : "") + "\"";
		if (auto* number = dynamic_cast<UI::CNumberLine*>(window))
			json += ",\"number\":\"" + JsonEscape(number->GetNumber()) + "\"";
		if (auto* slot = dynamic_cast<UI::CSlotWindow*>(window))
			json += ",\"slots\":" + std::to_string(slot->GetSlotCount());
		if (auto* grid = dynamic_cast<UI::CGridSlotWindow*>(window))
		{
			json += ",\"gridX\":" + std::to_string(grid->GetGridXCount());
			json += ",\"gridY\":" + std::to_string(grid->GetGridYCount());
		}
		json += "}";
		return json;
	}

	// Depth-first walk of one layer: the window itself, then its children.
	inline void AppendWindowTree(std::string& out, UI::CWindow* window, int depth, bool& first)
	{
		if (!first)
			out += ",\n";
		first = false;
		out += std::string(static_cast<size_t>(depth) * 2, ' ');
		out += WindowJson(window);
		for (UI::CWindow* child : window->GetChildren())
		{
			if (child)
				AppendWindowTree(out, child, depth + 1, first);
		}
	}

	// Canonical snapshot: one line per window, depth-first in layer order.
	inline std::string SnapshotWindowManager(UI::CWindowManager& manager)
	{
		std::string out = "{\"windows\":[\n";
		bool first = true;
		for (UI::CWindow* window : manager.GetLayerWindowList())
		{
			if (window)
				AppendWindowTree(out, window, 1, first);
		}
		out += "\n]}\n";
		return out;
	}

} // namespace ui_test
