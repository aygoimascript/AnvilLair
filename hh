-- Anvil Hub — Christmas Edition — Lua — Roblox / Universal
-- White & Red UI, header image backdrop, oval tabs, no Santa cursor.

local Players = game:GetService("Players")
local RunService = game:GetService("RunService")
local UIS = game:GetService("UserInputService")
local TweenService = game:GetService("TweenService")

UIS.MouseIconEnabled = true

local player = Players.LocalPlayer
local character = player.Character or player.CharacterAdded:Wait()
local humanoid = character:WaitForChild("Humanoid")
local hrp = character:WaitForChild("HumanoidRootPart")

-- =========================
-- STATE
-- =========================
local equipped = {}
local equippedState = {}
local autoSTEnabled = false
local stSmoothness = 0.05
local stRange = 150
local wasJumping = false

local walkSpeedEnabled = false
local loopSpeed = 20
local jumpHeightEnabled = false
local jumpForce = 80
local gravityEnabled = false
local boostEnabled = false
local boostPower = 90
local hitboxEnabled = false
local hitboxSize = 2
local hitboxTransparency = 0.5
local stickyEnabled = false
local stickyPullStrength = 1.2
local stickyStickiness = 1.2
local stickyBoostPower = 45
local currentTrack = nil

-- =========================
-- CHRISTMAS THEME
-- =========================
local THEME = {
    bg      = Color3.fromRGB(250, 246, 246),
    header  = Color3.fromRGB(255, 255, 255),
    panel   = Color3.fromRGB(245, 240, 240),
    stroke  = Color3.fromRGB(200, 40, 50),
    accent  = Color3.fromRGB(200, 30, 40),
    accent2 = Color3.fromRGB(230, 60, 70),
    text    = Color3.fromRGB(35, 20, 22),
    dim     = Color3.fromRGB(120, 90, 95),
    slider  = Color3.fromRGB(220, 210, 210),
}

local FONT  = Enum.Font.Garamond
local FONTB = Enum.Font.Garamond

local function new(class, props)
    local i = Instance.new(class)
    for k, v in pairs(props) do i[k] = v end
    return i
end

local function corner(p, r)
    local c = Instance.new("UICorner")
    c.CornerRadius = UDim.new(0, r or 6)
    c.Parent = p
end

local function stroke(p, c, t)
    local s = Instance.new("UIStroke")
    s.Color = c or THEME.stroke
    s.Thickness = t or 1
    s.ApplyStrokeMode = Enum.ApplyStrokeMode.Border
    s.Parent = p
    return s
end

-- =========================
-- SCREEN GUI
-- =========================
local sg = new("ScreenGui", {
    Name = "AnvilHubChristmas",
    ResetOnSpawn = false,
    ZIndexBehavior = Enum.ZIndexBehavior.Sibling,
    Parent = player:WaitForChild("PlayerGui")
})

-- =========================
-- MAIN WINDOW
-- =========================
local W, H = 720, 480
local main = new("Frame", {
    Size = UDim2.new(0, W, 0, H),
    Position = UDim2.new(0.5, -W/2, 0.5, -H/2),
    BackgroundColor3 = THEME.bg,
    BorderSizePixel = 0,
    ZIndex = 5,
    Parent = sg
})
corner(main, 10)
local mainStroke = stroke(main, THEME.stroke, 2)

-- Paint throw-in
main.Position = UDim2.new(0.5, -W/2 - 400, 0.5, -H/2 - 200)
main.Size = UDim2.new(0, 0, 0, 0)
main.BackgroundTransparency = 1
TweenService:Create(main, TweenInfo.new(0.45, Enum.EasingStyle.Back, Enum.EasingDirection.Out), {
    Size = UDim2.new(0, W, 0, H),
    Position = UDim2.new(0.5, -W/2, 0.5, -H/2),
    BackgroundTransparency = 0
}):Play()

-- =========================
-- SNOW INSIDE WINDOW
-- =========================
local snow = new("Frame", {
    Size = UDim2.new(1, 0, 1, 0),
    BackgroundTransparency = 1,
    ClipsDescendants = true,
    ZIndex = 6,
    Parent = main
})
task.spawn(function()
    while main.Parent do
        local flake = new("Frame", {
            Size = UDim2.new(0, math.random(2, 4), 0, math.random(2, 4)),
            Position = UDim2.new(math.random(), 0, -0.05, 0),
            BackgroundColor3 = Color3.fromRGB(255, 255, 255),
            BackgroundTransparency = 0.3,
            BorderSizePixel = 0,
            ZIndex = 7,
            Parent = snow
        })
        corner(flake, 99)
        local t = math.random(4, 8)
        TweenService:Create(flake, TweenInfo.new(t, Enum.EasingStyle.Linear), {
            Position = UDim2.new(flake.Position.X.Scale, 0, 1.05, 0),
            BackgroundTransparency = 1
        }):Play()
        task.delay(t, function() flake:Destroy() end)
        task.wait(0.12)
    end
end)

-- =========================
-- HEADER + SNOWY FOREST BACKDROP
-- =========================
local header = new("Frame", {
    Size = UDim2.new(1, 0, 0, 78),
    BackgroundColor3 = THEME.header,
    BorderSizePixel = 0,
    ClipsDescendants = true,
    ZIndex = 8,
    Parent = main
})
corner(header, 10)

-- Snowy forest image behind the top of the script, lowered opacity
local headerImage = new("ImageLabel", {
    Size = UDim2.new(1, 0, 1, 0),
    Position = UDim2.new(0, 0, 0, 0),
    BackgroundTransparency = 1,
    Image = "rbxassetid://124044118866386",
    ScaleType = Enum.ScaleType.Crop,
    ImageTransparency = 0.62,
    ZIndex = 8,
    Parent = header
})

-- Soft white wash so the red title stays readable on the snow
local headerWash = new("Frame", {
    Size = UDim2.new(1, 0, 1, 0),
    BackgroundColor3 = Color3.fromRGB(255, 255, 255),
    BackgroundTransparency = 0.72,
    BorderSizePixel = 0,
    ZIndex = 8,
    Parent = header
})

new("TextLabel", {
    Size = UDim2.new(0, 220, 0, 22),
    Position = UDim2.new(0, 18, 0, 10),
    BackgroundTransparency = 1,
    Text = "Anvil Hub",
    Font = FONTB,
    TextSize = 20,
    TextColor3 = THEME.accent,
    TextXAlignment = Enum.TextXAlignment.Left,
    ZIndex = 9,
    Parent = header
})
new("TextLabel", {
    Size = UDim2.new(0, 220, 0, 16),
    Position = UDim2.new(0, 18, 0, 33),
    BackgroundTransparency = 1,
    Text = "Christmas build",
    Font = FONT,
    TextSize = 14,
    TextColor3 = THEME.dim,
    TextXAlignment = Enum.TextXAlignment.Left,
    ZIndex = 9,
    Parent = header
})

local closeBtn = new("TextButton", {
    Size = UDim2.new(0, 30, 0, 30),
    Position = UDim2.new(1, -42, 0, 10),
    BackgroundColor3 = THEME.accent2,
    Text = "✕",
    Font = FONTB,
    TextSize = 16,
    TextColor3 = Color3.fromRGB(255, 255, 255),
    AutoButtonColor = false,
    ZIndex = 9,
    Parent = header
})
corner(closeBtn, 5)
closeBtn.MouseButton1Click:Connect(function()
    UIS.MouseIconEnabled = true
    if gravityEnabled then workspace.Gravity = 196.2 end
    if walkSpeedEnabled and humanoid then humanoid.WalkSpeed = 20 end
    if hitboxEnabled then
        for _, p in pairs(Players:GetPlayers()) do
            if p ~= player and p.Character then
                local r = p.Character:FindFirstChild("HumanoidRootPart")
                if r then r.Size = Vector3.new(2, 2, 1); r.Transparency = 1 end
            end
        end
    end
    for _, part in pairs(equipped) do if part then part:Destroy() end end
    if currentTrack then currentTrack:Stop(); currentTrack:Destroy() end
    sg:Destroy()
end)

-- Drag
local dragging, dragStart, startPos
header.InputBegan:Connect(function(input)
    if input.UserInputType == Enum.UserInputType.MouseButton1 then
        dragging = true
        dragStart = input.Position
        startPos = main.Position
    end
end)
UIS.InputChanged:Connect(function(input)
    if dragging and input.UserInputType == Enum.UserInputType.MouseMovement then
        local d = input.Position - dragStart
        main.Position = UDim2.new(startPos.X.Scale, startPos.X.Offset + d.X, startPos.Y.Scale, startPos.Y.Offset + d.Y)
    end
end)
UIS.InputEnded:Connect(function(input)
    if input.UserInputType == Enum.UserInputType.MouseButton1 then dragging = false end
end)

-- Left Ctrl hide
local hidden = false
UIS.InputBegan:Connect(function(input, gp)
    if gp then return end
    if input.KeyCode == Enum.KeyCode.LeftControl then
        hidden = not hidden
        main.Visible = not hidden
    end
end)

-- =========================
-- OVAL TAB BAR
-- =========================
local tabBar = new("Frame", {
    Size = UDim2.new(1, -24, 0, 48),
    Position = UDim2.new(0, 12, 0, 84),
    BackgroundColor3 = THEME.header,
    BorderSizePixel = 0,
    ZIndex = 8,
    Parent = main
})
corner(tabBar, 24)
stroke(tabBar, THEME.stroke, 1.5)

new("UIListLayout", {
    FillDirection = Enum.FillDirection.Horizontal,
    Padding = UDim.new(0, 8),
    SortOrder = Enum.SortOrder.LayoutOrder,
    VerticalAlignment = Enum.VerticalAlignment.Center,
    Parent = tabBar
})
new("UIPadding", {
    PaddingLeft = UDim.new(0, 8),
    PaddingRight = UDim.new(0, 8),
    Parent = tabBar
})

local content = new("Frame", {
    Size = UDim2.new(1, 0, 1, -144),
    Position = UDim2.new(0, 0, 0, 136),
    BackgroundTransparency = 1,
    ZIndex = 8,
    Parent = main
})

local tabs = {}
local function createTab(name)
    local btn = new("TextButton", {
        Size = UDim2.new(0, 110, 0, 36),
        BackgroundColor3 = THEME.panel,
        Text = name,
        Font = FONTB,
        TextSize = 15,
        TextColor3 = THEME.dim,
        AutoButtonColor = false,
        ZIndex = 9,
        Parent = tabBar
    })
    corner(btn, 18)
    stroke(btn, THEME.stroke, 1)

    local page = new("ScrollingFrame", {
        Size = UDim2.new(1, 0, 1, 0),
        BackgroundTransparency = 1,
        BorderSizePixel = 0,
        CanvasSize = UDim2.new(0, 0, 0, 0),
        AutomaticCanvasSize = Enum.AutomaticSize.Y,
        ScrollBarThickness = 4,
        ScrollBarImageColor3 = THEME.accent,
        Visible = false,
        ZIndex = 9,
        Parent = content
    })
    new("UIListLayout", {Padding = UDim.new(0, 10), SortOrder = Enum.SortOrder.LayoutOrder, Parent = page})
    new("UIPadding", {PaddingTop = UDim.new(0, 10), PaddingLeft = UDim.new(0, 12), PaddingRight = UDim.new(0, 12), PaddingBottom = UDim.new(0, 14), Parent = page})

    btn.MouseButton1Click:Connect(function()
        for _, t in ipairs(tabs) do
            t.btn.BackgroundColor3 = THEME.panel
            t.btn.TextColor3 = THEME.dim
            t.page.Visible = false
        end
        btn.BackgroundColor3 = THEME.accent
        btn.TextColor3 = Color3.fromRGB(255, 255, 255)
        page.Visible = true
    end)

    table.insert(tabs, {btn = btn, page = page})
    return page
end

-- =========================
-- UI HELPERS
-- =========================
local order = 0
local function section(parent, text)
    order += 1
    local h = new("Frame", {Size = UDim2.new(1, 0, 0, 26), BackgroundTransparency = 1, LayoutOrder = order, Parent = parent})
    new("TextLabel", {Size = UDim2.new(1, 0, 1, 0), BackgroundTransparency = 1, Text = text, Font = FONTB, TextSize = 15, TextColor3 = THEME.accent, TextXAlignment = Enum.TextXAlignment.Left, Parent = h})
end

local function toggle(parent, text, getter, setter)
    order += 1
    local row = new("Frame", {Size = UDim2.new(1, 0, 0, 38), BackgroundColor3 = THEME.panel, LayoutOrder = order, Parent = parent})
    corner(row, 6)
    stroke(row, THEME.slider, 1)
    new("TextLabel", {Size = UDim2.new(1, -70, 1, 0), Position = UDim2.new(0, 12, 0, 0), BackgroundTransparency = 1, Text = text, Font = FONT, TextSize = 15, TextColor3 = THEME.text, TextXAlignment = Enum.TextXAlignment.Left, Parent = row})
    local sw = new("Frame", {Size = UDim2.new(0, 42, 0, 22), Position = UDim2.new(1, -54, 0.5, -11), BackgroundColor3 = getter() and THEME.accent or THEME.slider, Parent = row})
    corner(sw, 11)
    local knob = new("Frame", {Size = UDim2.new(0, 16, 0, 16), Position = getter() and UDim2.new(1, -18, 0.5, -8) or UDim2.new(0, 3, 0.5, -8), BackgroundColor3 = Color3.fromRGB(255, 255, 255), Parent = sw})
    corner(knob, 8)
    local btn = new("TextButton", {Size = UDim2.new(1, 0, 1, 0), BackgroundTransparency = 1, Text = "", Parent = row})
    btn.MouseButton1Click:Connect(function()
        local v = not getter()
        setter(v)
        TweenService:Create(sw, TweenInfo.new(0.15), {BackgroundColor3 = v and THEME.accent or THEME.slider}):Play()
        TweenService:Create(knob, TweenInfo.new(0.15), {Position = v and UDim2.new(1, -18, 0.5, -8) or UDim2.new(0, 3, 0.5, -8)}):Play()
    end)
end

local function slider(parent, text, minV, maxV, default, suffix, setter)
    order += 1
    local row = new("Frame", {Size = UDim2.new(1, 0, 0, 46), BackgroundColor3 = THEME.panel, LayoutOrder = order, Parent = parent})
    corner(row, 6)
    stroke(row, THEME.slider, 1)
    new("TextLabel", {Size = UDim2.new(0, 200, 0, 16), Position = UDim2.new(0, 12, 0, 6), BackgroundTransparency = 1, Text = text, Font = FONT, TextSize = 14, TextColor3 = THEME.dim, TextXAlignment = Enum.TextXAlignment.Left, Parent = row})
    local valLbl = new("TextLabel", {Size = UDim2.new(0, 60, 0, 16), Position = UDim2.new(1, -70, 0, 6), BackgroundTransparency = 1, Text = tostring(default) .. (suffix or ""), Font = FONT, TextSize = 14, TextColor3 = THEME.accent, TextXAlignment = Enum.TextXAlignment.Right, Parent = row})
    local track = new("Frame", {Size = UDim2.new(1, -24, 0, 6), Position = UDim2.new(0, 12, 0, 30), BackgroundColor3 = THEME.slider, Parent = row})
    corner(track, 3)
    local fill = new("Frame", {Size = UDim2.new((default - minV) / (maxV - minV), 0, 1, 0), BackgroundColor3 = THEME.accent, Parent = track})
    corner(fill, 3)
    local btn = new("TextButton", {Size = UDim2.new(1, 0, 1, 0), BackgroundTransparency = 1, Text = "", Parent = track})
    local dragging2 = false
    btn.MouseButton1Down:Connect(function() dragging2 = true end)
    UIS.InputEnded:Connect(function(input) if input.UserInputType == Enum.UserInputType.MouseButton1 then dragging2 = false end end)
    UIS.InputChanged:Connect(function(input)
        if dragging2 and input.UserInputType == Enum.UserInputType.MouseMovement then
            local rel = math.clamp((input.Position.X - track.AbsolutePosition.X) / track.AbsoluteSize.X, 0, 1)
            local val = minV + rel * (maxV - minV)
            if maxV - minV <= 1 then val = math.floor(val * 100 + 0.5) / 100 else val = math.floor(val + 0.5) end
            fill.Size = UDim2.new(rel, 0, 1, 0)
            valLbl.Text = tostring(val) .. (suffix or "")
            setter(val)
        end
    end)
end

local function button(parent, text, callback)
    order += 1
    local b = new("TextButton", {Size = UDim2.new(1, 0, 0, 38), BackgroundColor3 = THEME.panel, Text = text, Font = FONTB, TextSize = 15, TextColor3 = THEME.text, AutoButtonColor = false, LayoutOrder = order, Parent = parent})
    corner(b, 6)
    stroke(b, THEME.slider, 1)
    b.MouseEnter:Connect(function() TweenService:Create(b, TweenInfo.new(0.12), {BackgroundColor3 = THEME.accent, TextColor3 = Color3.fromRGB(255,255,255)}):Play() end)
    b.MouseLeave:Connect(function() TweenService:Create(b, TweenInfo.new(0.12), {BackgroundColor3 = THEME.panel, TextColor3 = THEME.text}):Play() end)
    b.MouseButton1Click:Connect(callback)
end

-- =========================
-- TABS
-- =========================
local playerPage = createTab("Main")
local clothingPage = createTab("Clothing")
local emotesPage = createTab("Emotes")
local stickyPage = createTab("Sticky")
local autoSTPage = createTab("Auto ST")

-- =========================
-- MAIN
-- =========================
section(playerPage, "PLAYER CONTROLS")
toggle(playerPage, "Walk Speed", function() return walkSpeedEnabled end, function(v) walkSpeedEnabled = v; if not v and humanoid then humanoid.WalkSpeed = 20 end end)
slider(playerPage, "Walk Speed Value", 20, 100, 20, "", function(v) loopSpeed = v end)
toggle(playerPage, "Jump Power", function() return jumpHeightEnabled end, function(v) jumpHeightEnabled = v end)
slider(playerPage, "Jump Power Value", 40, 200, 80, "", function(v) jumpForce = v end)
toggle(playerPage, "Boost Power", function() return boostEnabled end, function(v) boostEnabled = v end)
slider(playerPage, "Boost Power Value", 20, 220, 90, "", function(v) boostPower = v end)
toggle(playerPage, "Custom Gravity", function() return gravityEnabled end, function(v) gravityEnabled = v; if not v then workspace.Gravity = 196.2 end end)
slider(playerPage, "Gravity", 50, 500, 196, "", function(v) if gravityEnabled then workspace.Gravity = v end end)
toggle(playerPage, "Hitbox Expand", function() return hitboxEnabled end, function(v) hitboxEnabled = v end)
slider(playerPage, "Hitbox Size", 1, 10, 2, "", function(v) hitboxSize = v end)
slider(playerPage, "Hitbox Transparency", 0, 1, 0.5, "", function(v) hitboxTransparency = v end)

-- =========================
-- CLOTHING
-- =========================
local ITEMS = {
    Coldstare = { mesh = "rbxassetid://5028704943", texture = "rbxassetid://5047708728", parent = "UpperTorso", scale = Vector3.new(1, 1, 1), offset = CFrame.new(0, 0.15, 0.65) * CFrame.Angles(0, math.rad(180), 0) },
    DesertVest = { mesh = "rbxassetid://11755494017", texture = "rbxassetid://11755494031", parent = "UpperTorso", scale = Vector3.new(0.73, 1.13, 0.75), offset = CFrame.new(0, 0, -0.05) },
    DRC = { mesh = "rbxassetid://6541224713", texture = "rbxassetid://7833727918", parent = "Head", scale = Vector3.new(1.01, 1.01, 1.01), offset = CFrame.new(0, 0.91, 0.11) * CFrame.Angles(0, math.rad(90), 0) },
    Keff = { mesh = "rbxassetid://14156626934", texture = "rbxassetid://14156781317", parent = "Head", scale = Vector3.new(0.9, 0.9, 0.9), offset = CFrame.new(-0.06, 0.38, 0.1) * CFrame.Angles(0, math.rad(180), 0) },
    PinkScene = { mesh = "rbxassetid://73581570515279", texture = "rbxassetid://86617487565011", parent = "Head", scale = Vector3.new(0.95, 0.95, 0.95), offset = CFrame.new(0, 0.18, 0) * CFrame.Angles(0, math.rad(180), 0) },
    SeeingStars = { mesh = "rbxassetid://62139052", texture = "rbxassetid://62139103", parent = "Head", scale = Vector3.new(1.05, 1.05, 1.05), offset = CFrame.new(0, 0.05, -0.45) },
    Subarctic = { mesh = "rbxassetid://39200112", texture = "rbxassetid://39200088", parent = "Head", scale = Vector3.new(1.02, 1.02, 1.02), offset = CFrame.new(0, 0.27, 0) },
    TacticalVest = { mesh = "rbxassetid://11754584493", texture = "rbxassetid://11754584535", parent = "UpperTorso", scale = Vector3.new(0.73, 1.13, 0.75), offset = CFrame.new(0, 0, -0.05) },
    WhiteTowel = { mesh = "rbxassetid://6919149797", texture = "rbxassetid://6923948446", parent = "LowerTorso", scale = Vector3.new(1, 1, 1), offset = CFrame.new(0.55, -0.65, -0.15) * CFrame.Angles(0, math.rad(90), 0) },
    Ushanka = { mesh = "rbxassetid://12710398184", texture = "rbxassetid://12710399814", parent = "Head", scale = Vector3.new(1, 1, 1), offset = CFrame.new(0, 0.3, 0) * CFrame.Angles(0, math.rad(180), 0) },
    RedShades = { mesh = "rbxassetid://132282961032642", texture = "rbxassetid://112131332401032", parent = "Head", scale = Vector3.new(1.05, 1.05, 1.05), offset = CFrame.new(0, 0.27, -0.14) * CFrame.Angles(0, math.rad(180), 0) },
    LavaScene = { mesh = "http://www.roblox.com/asset/?id=83490415", texture = "http://www.roblox.com/asset/?id=83491029", parent = "Head", scale = Vector3.new(1, 1, 1), offset = CFrame.new(-0.09, 0.09, 0.2) },
    PoliceVest = { mesh = "rbxassetid://10692364338", texture = "rbxassetid://10691986674", parent = "UpperTorso", scale = Vector3.new(0.7, 1.1, 0.73), offset = CFrame.new(0, -0.1, 0.02) },
    DarkRubyCrown = { mesh = "rbxassetid://439945661", texture = "rbxassetid://439946249", parent = "Head", scale = Vector3.new(1, 1, 1), offset = CFrame.new(0, 0.65, 0) }
}

local function equipItem(name)
    if equipped[name] then return end
    local data = ITEMS[name]
    if not data then return end
    local parent = character:FindFirstChild(data.parent)
    if not parent then return end
    local part = Instance.new("Part")
    part.Size = Vector3.new(1, 1, 1); part.CanCollide = false; part.Massless = true; part.Parent = character
    local mesh = Instance.new("SpecialMesh")
    mesh.MeshType = Enum.MeshType.FileMesh; mesh.MeshId = data.mesh; mesh.TextureId = data.texture; mesh.Scale = data.scale; mesh.Parent = part
    local weld = Instance.new("Motor6D")
    weld.Part0 = parent; weld.Part1 = part; weld.C0 = data.offset; weld.Parent = parent
    part.CFrame = parent.CFrame * data.offset
    equipped[name] = part
end

local function unequipItem(name)
    if equipped[name] then equipped[name]:Destroy(); equipped[name] = nil end
end

local function reapplyClothing()
    for name, isOn in pairs(equippedState) do
        if isOn then equipItem(name) end
    end
end

section(clothingPage, "RESPAWN-SAFE CLOTHING")
local sorted = {}
for name, _ in pairs(ITEMS) do table.insert(sorted, name) end
table.sort(sorted)
for _, name in ipairs(sorted) do
    toggle(clothingPage, name, function() return equippedState[name] or false end, function(v)
        equippedState[name] = v
        if v then equipItem(name) else unequipItem(name) end
    end)
end

player.CharacterAdded:Connect(function(char)
    character = char
    humanoid = char:WaitForChild("Humanoid")
    hrp = char:WaitForChild("HumanoidRootPart")
    task.wait(0.5)
    reapplyClothing()
end)

-- =========================
-- EMOTES
-- =========================
local Emotes = {
    ["Bop"] = 8028669437, ["BBS"] = 2178463446, ["Hackers"] = 10714364213, ["Ball Spin"] = 14215798544,
    ["Gronk Spike"] = 13782932458, ["Griddy"] = 8028694339, ["Smith Knicks"] = 15312473847, ["Head Dribble"] = 133666867152446,
    ["Sturdy"] = 14215791622, ["Mop"] = 14215807283, ["Samurai Slash"] = 15249657798, ["Dimension"] = 5618747341,
    ["Take The L"] = 2293391158, ["Goopie"] = 5439090599, ["Headless"] = 5704065738, ["Moon"] = 14216002323,
    ["Neighborly Hang"] = 11006145037, ["Worm"] = 3471311681, ["Hacky Sack"] = 14220954146, ["Goodnight"] = 1537577247,
    ["Head Spin"] = 14920821886, ["Keep It Hot"] = 85267023718407, ["Peanut Butter Jelly Time"] = 5433555683, ["Memphis Pregame"] = 14138482621
}

local function playEmote(id)
    if currentTrack then currentTrack:Stop(); currentTrack:Destroy(); currentTrack = nil end
    local hum = character:FindFirstChildOfClass("Humanoid")
    if hum then
        local anim = Instance.new("Animation")
        anim.AnimationId = "rbxassetid://" .. tostring(id)
        currentTrack = hum:LoadAnimation(anim)
        currentTrack.Looped = true
        currentTrack:Play()
    end
end

section(emotesPage, "EMOTE PLAYER")
local sortedEmotes = {}
for name, _ in pairs(Emotes) do table.insert(sortedEmotes, name) end
table.sort(sortedEmotes)
for _, name in ipairs(sortedEmotes) do
    button(emotesPage, name, function() playEmote(Emotes[name]) end)
end
button(emotesPage, "Stop Emote", function()
    if currentTrack then currentTrack:Stop(); currentTrack:Destroy(); currentTrack = nil end
end)

-- =========================
-- STICKY
-- =========================
section(stickyPage, "STICKY HEAD")
toggle(stickyPage, "Enable Sticky Head", function() return stickyEnabled end, function(v) stickyEnabled = v end)
slider(stickyPage, "Pull Strength", 1, 5, 1.2, "x", function(v) stickyPullStrength = v end)
slider(stickyPage, "Stickiness", 1, 5, 1.2, "x", function(v) stickyStickiness = v end)
slider(stickyPage, "Boost Power", 20, 80, 45, "", function(v) stickyBoostPower = v end)

local function getClosestPlayer()
    if not hrp then return nil end
    local nearest, dist = nil, 35
    for _, p in pairs(Players:GetPlayers()) do
        if p ~= player and p.Character then
            local r = p.Character:FindFirstChild("HumanoidRootPart")
            local h = p.Character:FindFirstChild("Humanoid")
            if r and h and h.Health > 0 then
                local d = (r.Position - hrp.Position).Magnitude
                if d < dist then dist = d; nearest = p end
            end
        end
    end
    return nearest
end

RunService.RenderStepped:Connect(function()
    if not stickyEnabled or not hrp or not humanoid then return end
    local target = getClosestPlayer()
    if not target then return end
    local head = target.Character:FindFirstChild("Head")
    if not head then return end
    if humanoid.FloorMaterial == Enum.Material.Air then
        local headPos = head.Position + Vector3.new(0, 1.6, 0)
        local offset = headPos - hrp.Position
        local dist = offset.Magnitude
        local vel = hrp.AssemblyLinearVelocity
        if dist > 2.5 then
            local desired = offset.Unit * (stickyPullStrength * 18)
            hrp.AssemblyLinearVelocity = Vector3.new(vel.X + (desired.X - vel.X) * 0.25, vel.Y, vel.Z + (desired.Z - vel.Z) * 0.25)
        end
        if dist <= 3 then
            local horiz = Vector3.new(offset.X, 0, offset.Z)
            if horiz.Magnitude > 0 then hrp.AssemblyLinearVelocity += horiz.Unit * (stickyStickiness * 5) end
        end
        if dist <= 2 then
            hrp.AssemblyLinearVelocity = Vector3.new(offset.X * (stickyStickiness * 5), hrp.AssemblyLinearVelocity.Y, offset.Z * (stickyStickiness * 5))
        end
        if dist <= 1.2 then
            hrp.AssemblyLinearVelocity = Vector3.new(offset.X * (stickyStickiness * 6), hrp.AssemblyLinearVelocity.Y, offset.Z * (stickyStickiness * 6))
        end
    end
end)

-- =========================
-- AUTO ST
-- =========================
section(autoSTPage, "AUTO SIDE TECH")
toggle(autoSTPage, "Enable Auto Side Tech", function() return autoSTEnabled end, function(v) autoSTEnabled = v end)
slider(autoSTPage, "Smoothness", 0.01, 0.25, 0.05, "", function(v) stSmoothness = v end)
slider(autoSTPage, "Range", 50, 500, 150, " st", function(v) stRange = v end)

RunService.Heartbeat:Connect(function()
    if not autoSTEnabled or not character or not hrp or not humanoid then return end
    local isJumping = (humanoid:GetState() == Enum.HumanoidStateType.Jumping or humanoid.Jump)
    if isJumping and not wasJumping then
        local look = hrp.CFrame.LookVector
        local targetDir = hrp.CFrame.RightVector
        local blend = look:Lerp(targetDir, 1 - stSmoothness)
        hrp.CFrame = CFrame.lookAt(hrp.Position, hrp.Position + blend)
    end
    wasJumping = isJumping
end)

-- Default tab
tabs[1].btn.BackgroundColor3 = THEME.accent
tabs[1].btn.TextColor3 = Color3.fromRGB(255, 255, 255)
tabs[1].page.Visible = true

-- Bottom bar
local bottom = new("Frame", {
    Size = UDim2.new(1, 0, 0, 28),
    Position = UDim2.new(0, 0, 1, -28),
    BackgroundColor3 = THEME.header,
    BorderSizePixel = 0,
    ZIndex = 8,
    Parent = main
})
new("TextLabel", {
    Size = UDim2.new(0, 260, 1, 0),
    Position = UDim2.new(0, 12, 0, 0),
    BackgroundTransparency = 1,
    Text = "Anvil Hub • Left Ctrl to hide",
    Font = FONT,
    TextSize = 12,
    TextColor3 = THEME.dim,
    TextXAlignment = Enum.TextXAlignment.Left,
    ZIndex = 9,
    Parent = bottom
})

RunService.Heartbeat:Connect(function()
    if walkSpeedEnabled and humanoid then
        humanoid.WalkSpeed = loopSpeed
    end
end)
