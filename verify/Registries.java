import java.nio.file.*;
import java.util.*;
import net.minecraft.SharedConstants;
import net.minecraft.core.component.DataComponents;
import net.minecraft.core.registries.*;
import net.minecraft.server.Bootstrap;
import net.minecraft.world.entity.*;
import net.minecraft.world.entity.ai.attributes.*;
import net.minecraft.world.item.*;

/** The numbers of every entity and item of the game. args: unused, answers. */
public class Registries {
    static double of(AttributeSupplier s, net.minecraft.core.Holder<Attribute> a) { return s != null && s.hasAttribute(a) ? s.getBaseValue(a) : Double.NaN; }

    public static void main(String[] a) throws Exception {
        SharedConstants.tryDetectVersion();
        Bootstrap.bootStrap();
        try (var w = Files.newBufferedWriter(Path.of(a[1]))) {
            for (EntityType<?> t : BuiltInRegistries.ENTITY_TYPE) {
                @SuppressWarnings("unchecked") AttributeSupplier s = DefaultAttributes.hasSupplier(t) ? DefaultAttributes.getSupplier((EntityType<? extends LivingEntity>) t) : null;
                w.write("entity|" + BuiltInRegistries.ENTITY_TYPE.getKey(t).getPath() + "|" + t.getCategory().getName() + "|" + t.getWidth() + " " + t.getHeight() + " " + t.getDimensions().eyeHeight()
                    + " " + of(s, Attributes.MAX_HEALTH) + " " + of(s, Attributes.MOVEMENT_SPEED) + " " + of(s, Attributes.ATTACK_DAMAGE) + " " + of(s, Attributes.FOLLOW_RANGE) + " " + of(s, Attributes.ARMOR)
                    + " " + of(s, Attributes.KNOCKBACK_RESISTANCE) + " " + of(s, Attributes.FLYING_SPEED) + " " + of(s, Attributes.JUMP_STRENGTH) + " " + of(s, Attributes.GRAVITY) + " " + of(s, Attributes.STEP_HEIGHT)
                    + " " + of(s, Attributes.SAFE_FALL_DISTANCE) + " " + (t.fireImmune() ? 1 : 0) + "\n");
            }
            for (Item i : BuiltInRegistries.ITEM) w.write("item|" + BuiltInRegistries.ITEM.getKey(i).getPath() + "\n");
        }
        System.out.flush();
        Runtime.getRuntime().halt(0);
    }
}
