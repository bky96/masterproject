-- Funktion für den Trigger
CREATE OR REPLACE FUNCTION update_stock_amount()
RETURNS TRIGGER AS $$
BEGIN
    -- Aktualisiere stock_amount in materials
    UPDATE materials
    SET stock_amount = GREATEST(NEW.change_amount,0)
    WHERE id = NEW.material_id;

    RETURN NEW;
END;
$$ LANGUAGE plpgsql;

-- Trigger erstellen
CREATE TRIGGER update_material_stock
    AFTER INSERT ON stock_movements
    FOR EACH ROW
    EXECUTE FUNCTION update_stock_amount();